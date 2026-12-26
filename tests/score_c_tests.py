"""Regression tests for scripts/score_c.py, which scores the C of functions that have an original assembly body too.

Runs under ctest (score_c_tests) with plain Python 3: no game data, no compiler. The object files are written here. The
tests that disassemble need capstone and are skipped without it; the exact build in CI has it.

What they pin down:
  * Names of Visual C++, sections, symbols, relocations and strings are read from object files as they are.
  * The repository's functions with two bodies are all found, each with one address.
  * Two bodies that do the same score 1.0 although the assembly names strings, constants, variables and switch tables in
    another way, and one other constant, jump or variable is a difference.
"""
import contextlib
import io
import os
import struct
import sys
import tempfile
import unittest

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
sys.path.insert(0, os.path.join(ROOT, "scripts"))
import score_c  # noqa: E402

try:
    import capstone  # noqa: F401
except ImportError:
    capstone = None

UNDEFINED, FUNCTION, EXTERNAL, STATIC, LABEL = 0, 0x20, 2, 3, 6
DIR32, REL32 = score_c.RELOC_DIR32, score_c.RELOC_REL32


def object_file(sections, symbols):
    """The bytes of a COFF object file. sections: [(name, bytes, [(offset, symbol number, kind)])], symbols: [(name,
    value, section number from 1 or UNDEFINED, type, class)]. Names of over 8 characters go to the string table."""
    at = 20 + 40 * len(sections)
    headers, bodies = b"", b""
    for name, body, relocs in sections:
        headers += struct.pack("<8sIIIIIIHHI", name, 0, 0, len(body), at, at + len(body), 0, len(relocs), 0, 0)
        packed = body + b"".join(struct.pack("<IIH", *r) for r in relocs)
        bodies += packed
        at += len(packed)
    table, names = b"", b""
    for name, value, section, kind, storage in symbols:
        raw = name.encode()
        if len(raw) > 8:
            raw, names = struct.pack("<II", 0, 4 + len(names)), names + raw + b"\0"
        table += struct.pack("<8sIhHBB", raw, value, section, kind, storage, 0)
    return (struct.pack("<HHIIIHH", 0x14C, len(sections), 0, at, len(symbols), 0, 0) + headers + bodies + table
            + struct.pack("<I", 4 + len(names)) + names)


def build(folder, files):
    """A Build with {source below src/original: bytes of its object file}, laid out as CMake does."""
    for source, data in files.items():
        where, name = os.path.split(source)
        path = os.path.join(folder, "src", "original", where, "CMakeFiles", "c2_common.dir", name + ".obj")
        os.makedirs(os.path.dirname(path), exist_ok=True)
        with open(path, "wb") as f:
            f.write(data)
    return score_c.Build(folder)


class Reading(unittest.TestCase):
    def test_names(self):
        for symbol, name in (("_Cdecl", "Cdecl"), ("@Fast@8", "Fast"), ("_Std@4", "Std"), ("_gFile$S123", "gFile"),
                             ("_?local@?1??f@@9@9$S7", "local"), ("??_C@_03ABCD@abc?$AA@", "??_C@_03ABCD@abc?$AA@")):
            self.assertEqual(score_c.undecorated(symbol), name)

    def test_strings(self):
        known = {b"CARS", b"CAROUSEL", b""}
        self.assertEqual(score_c.the_string(b"CARS\0more", known), b"CARS")
        self.assertIsNone(score_c.the_string(b"CAR\0", known), "another string")
        self.assertIsNone(score_c.the_string(b"\0\0\0\0", known), "a variable that is 0")
        self.assertEqual(score_c.the_string(b"CARO", known), b"CAROUSEL", "only the first bytes are there")
        self.assertIsNone(score_c.the_string(b"CAR", known), "too few bytes to tell")

    def test_object_file(self):
        code = b"\x90" * 16 + b"\xc3" * 8
        data = object_file(
            [(b".text", code, [(1, 2, DIR32)]), (b".rdata", struct.pack("<f", 0.5) + b"hello\0", [])],
            [("@LongFunctionName@8", 0, 1, FUNCTION, EXTERNAL), ("_Second", 16, 1, FUNCTION, EXTERNAL),
             ("??_C@_05HELLO@", 4, 2, 0, EXTERNAL), ("_gOutside", 0, UNDEFINED, 0, EXTERNAL), ("$L1", 8, 1, 0, LABEL)])
        with tempfile.TemporaryDirectory() as folder:
            file = build(folder, {"game/a.c": data}).object_file("game/a.c")
        self.assertEqual(file.functions(), {"LongFunctionName": (1, 0, 16), "Second": (1, 16, 24)})
        self.assertEqual(file.sections[1][2], [(1, 2, DIR32)])
        self.assertEqual(file.strings(), {b"hello"})
        self.assertTrue(file.is_constant(file.symbols[2]))
        self.assertIsNone(file.data(file.symbols[3]), "defined in another file")
        self.assertIsNone(file.data(file.symbols[0]), "a function is no data")

    def test_a_build_finds_data_by_name_and_by_address(self):
        data = object_file([(b".data", b"\1\2\3\4", [])], [("_gThing_0068b870", 0, 1, 0, EXTERNAL)])
        with tempfile.TemporaryDirectory() as folder:
            made = build(folder, {"game/a.c": data})
            self.assertEqual(made.data("_gThing_0068b870"), b"\1\2\3\4")
            self.assertEqual(made.data(0x68B870), b"\1\2\3\4")
            self.assertIsNone(made.data("_gOther"))
            self.assertIsNone(made.object_file("game/not_built.c"))

    def test_addresses_from_comments(self):
        with tempfile.TemporaryDirectory() as folder:
            with open(os.path.join(folder, "a.c"), "w") as f:
                f.write("// GLOBAL: CARMA2_HW 0x0068b870\nint gNumbers[4] = { 1 };\n\n"
                        "// GLOBAL: CARMA2_HW 0x0068b880\nvoid (*gCallback)(int);\n\n"
                        "// FUNCTION: CARMA2_HW 0x00401000\n/* What it does. */\nint C2_HOOK_FASTCALL C2_FN(Foo)(int pA) {\n}\n")
            self.assertEqual(score_c.original_addresses(folder),
                             {"gNumbers": 0x68B870, "gCallback": 0x68B880, "Foo": 0x401000})

    def test_the_repository(self):
        found = list(score_c.two_body_functions())
        addresses = [address for _, _, address in found]
        self.assertEqual(len(set(addresses)), len(addresses), "an address is there twice")
        # Two functions are there twice under different names; the second one is marked UNLABELED.
        assembly = {int(n[:8], 16) for _, _, names in os.walk(os.path.join(score_c.extract_asm.ORIGINAL, "asm")) for n in names}
        self.assertEqual(set(addresses), assembly, "every function in src/original/asm is scored")


class Scores(unittest.TestCase):
    def test_score(self):
        self.assertEqual(score_c.score(["ret"], ["ret"]), 1.0)
        self.assertEqual(score_c.score(["push ebx", "ret"], ["push esi", "ret"]), 0.5)
        many = [str(i) for i in range(30000)]
        self.assertLess(score_c.score(many + ["ret"], many + ["leave"]), 1.0, "a difference never rounds to 1")

    def test_compare(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            worse = score_c.compare({"0x1": ["One", .5], "0x2": ["Two", .5], "0x3": ["Three", .5], "0x4": ["Four", 1.]},
                                    {"0x1": ["One", .4], "0x2": ["Two", .6], "0x3": ["Three", .5], "0x5": ["Five", 1.]})
        self.assertEqual(worse, ["0x1"])
        self.assertIn("2 changed, 1 new, 1 gone", out.getvalue())
        self.assertIn("0.5000 -> 0.6000  0x2 Two", out.getvalue())


@unittest.skipUnless(capstone, "needs capstone")
class Bodies(unittest.TestCase):
    """The same function as the assembly in the repository has it and as the compiler makes it from the C."""

    ADDRESS = 0x401000

    def lines(self, assembly, compiled, addresses=None):
        with tempfile.TemporaryDirectory() as folder:
            builds = [build(os.path.join(folder, n), {"game/a.c": d}) for n, d in (("asm", assembly), ("c", compiled))]
            files = [b.object_file("game/a.c") for b in builds]
            disassembler = score_c.Disassembler(addresses or {})
            strings = files[1].strings()
            return [disassembler.lines(b, f, f.functions()["Foo"], self.ADDRESS, strings, b is builds[0])
                    for b, f in zip(builds, files)]

    def test_constants_and_strings_by_value(self):
        # fld dword ptr [half]; push offset text; ret
        code = b"\xd9\x05" + bytes(4) + b"\x68" + bytes(4) + b"\xc3"

        def assembly(value, text):
            return object_file([(b".text", code, [(2, 1, DIR32), (7, 2, DIR32)]),
                                (b".data", struct.pack("<f", value) + text, [])],
                               [("_Foo", 0, 1, FUNCTION, EXTERNAL), ("_gMatchFloat_0058a45c", 0, 2, 0, EXTERNAL),
                                ("_gMatch_00591234", 4, 2, 0, EXTERNAL)])

        compiled = object_file([(b".text", code, [(2, 1, DIR32), (7, 2, DIR32)]), (b".rdata", struct.pack("<f", .9999), []),
                                (b".data", b"WHEEL\0", [])],
                               [("_Foo", 0, 1, FUNCTION, EXTERNAL), ("$T1234", 0, 2, 0, STATIC),
                                ("??_C@_05A@WHEEL@", 0, 3, 0, EXTERNAL)])
        same, c = self.lines(assembly(.9999, b"WHEEL\0"), compiled)
        self.assertEqual(same, c)
        self.assertEqual(c, ["fld dword ptr [<%s>]" % struct.pack("<f", .9999).hex(), "push 'WHEEL'", "ret"])
        other_number, c = self.lines(assembly(.999, b"WHEEL\0"), compiled)
        self.assertEqual([a == b for a, b in zip(other_number, c)], [False, True, True])
        other_text, c = self.lines(assembly(.9999, b"WHEELS\0"), compiled)
        self.assertEqual([a == b for a, b in zip(other_text, c)], [True, False, True])

    def test_variables_by_original_address(self):
        code = b"\xa1" + bytes(4) + b"\xc3"  # mov eax, [variable]; ret

        def body(name, addend=0):
            return object_file([(b".text", code[:1] + struct.pack("<I", addend) + code[5:], [(1, 1, DIR32)])],
                               [("_Foo", 0, 1, FUNCTION, EXTERNAL), (name, 0, UNDEFINED, 0, EXTERNAL)])

        known = {"gSpeed": 0x68B870, "gSpeeds": 0x68B868}
        original, c = self.lines(body("_gINT_0068b870"), body("_gSpeed"), known)
        self.assertEqual(original, c)
        original, c = self.lines(body("_gINT_0068b870"), body("_gSpeeds", 8), known)
        self.assertEqual(original, c)
        original, c = self.lines(body("_gINT_0068b870"), body("_gSpeeds", 4), known)
        self.assertNotEqual(original, c)

    def test_the_table_of_a_switch(self):
        # jmp dword ptr [eax*4 + table]; ret; table: two addresses
        code = b"\xff\x24\x85" + bytes(4) + b"\xc3"
        compiled = object_file([(b".text", code + bytes(8), [(3, 1, DIR32), (8, 2, DIR32), (12, 2, DIR32)])],
                               [("_Foo", 0, 1, FUNCTION, EXTERNAL), ("$L9", 8, 1, 0, LABEL), ("$L8", 7, 1, 0, LABEL)])
        in_place = struct.pack("<I", self.ADDRESS + 8)  # the assembly has the address in the original EXE as a number
        assembly = object_file([(b".text", code[:3] + in_place + code[7:] + b"\xde\xad\xbe\xef" * 2, [])],
                               [("_Foo", 0, 1, FUNCTION, EXTERNAL)])
        original, c = self.lines(assembly, compiled)
        self.assertEqual(c, ["jmp dword ptr [eax*4 + <label>]", "ret"])
        self.assertEqual(original, c)

    def test_jumps_and_calls(self):
        # test eax, eax; je +5; call helper; ret; then what the linker puts behind it
        code = b"\x85\xc0\x74\x05\xe8" + bytes(4) + b"\xc3"

        def body(code, helper, padding):
            return object_file([(b".text", code + padding, [(5, 1, REL32)])],
                               [("_Foo", 0, 1, FUNCTION, EXTERNAL), (helper, 0, UNDEFINED, FUNCTION, EXTERNAL)])

        original, c = self.lines(body(code, "@FUN_00456780@4", b"\xcc" * 6), body(code, "@Helper@4", b"\x90" * 6), {"Helper": 0x456780})
        self.assertEqual(original, c)
        self.assertEqual(c, ["test eax, eax", "je 0x5", "call <456780>", "ret"])
        farther = code.replace(b"\x74\x05", b"\x74\x06")
        original, c = self.lines(body(farther, "@Helper@4", b""), body(code, "@Helper@4", b""))
        self.assertEqual(score_c.score(original, c), 0.75)


if __name__ == "__main__":
    unittest.main()
