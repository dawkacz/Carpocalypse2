"""Regression tests for the original assembly in src/original/asm and the script that moves it there.

Runs under ctest (extract_asm_tests) with plain Python 3: no game data, no compiler.

What they pin down:
  * Moving a function out and joining it again gives back the original text, whatever stands around the
    function; code the script does not understand stays as it is.
  * In the repository, no C file holds assembly that extract_asm.py could move, every function in KEEP still
    exists, and every assembly file is included by exactly the C file it is named after.
  * Both bodies of a function have the same signature. Only one of them is compiled in any build, so no compiler
    would notice a difference.
"""
import os
import sys
import unittest

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
sys.path.insert(0, os.path.join(ROOT, "scripts"))
import extract_asm as ex  # noqa: E402

FAKE = os.path.join(ex.ORIGINAL, "game", "fake.c")
FUNCTION = """int before;

// FUNCTION: CARMA2_HW 0x00401AB0
// A comment about the port.
/* Another one,
 * over two lines. */
int C2_NAKED C2_HOOK_FASTCALL Fake(int pA,
    int pB) {
#ifndef CARPOCALYPSE2_MATCHING
#ifdef SOMETHING
    pA++;
#else
    pA--;
#endif
    return pA + pB;
#else
    __asm {
        lea eax, [ecx + edx]
        ret
    }
#endif
}

int after;
"""


def split(text):
    out, files, kept = ex.split(FAKE, text.split("\n"))
    return "\n".join(out), {name: "\n".join(lines) for name, lines in files.items()}, kept


class Move(unittest.TestCase):
    """split and join on a small file."""

    def test_the_two_bodies_are_separated(self):
        out, files, _ = split(FUNCTION)
        self.assertEqual(list(files), ["asm/game/fake/00401ab0_Fake.c"])
        asm = files["asm/game/fake/00401ab0_Fake.c"]
        self.assertNotIn("__asm", out)
        self.assertNotIn("return", asm)
        # reccmp scores the assembly only: exactly one body may carry the original's marker
        self.assertIn("// FUNCTION: CARMA2_HW 0x00401AB0\nint C2_NAKED C2_HOOK_FASTCALL Fake(int pA,\n    int pB) {\n    __asm {", asm)
        self.assertNotIn("CARMA2_HW", out)
        self.assertIn(" * over two lines. */\nint C2_HOOK_FASTCALL Fake(int pA,\n    int pB) {\n#ifdef SOMETHING", out)

    def test_join_is_the_exact_reverse(self):
        out, files, _ = split(FUNCTION)
        self.assertEqual("\n".join(ex.join(out.split("\n"), lambda name: files[name].split("\n"))), FUNCTION)

    def test_c2_fn_marks_only_the_c_body(self):
        marked = FUNCTION.replace("Fake(", "C2_FN(Fake)(")
        out, files, _ = split(marked)
        asm = files["asm/game/fake/00401ab0_Fake.c"]
        # the assembly is only compiled in the exact build, which has nothing to look up
        self.assertIn("int C2_NAKED C2_HOOK_FASTCALL Fake(int pA,", asm)
        self.assertIn("int C2_HOOK_FASTCALL C2_FN(Fake)(int pA,", out)
        self.assertEqual("\n".join(ex.join(out.split("\n"), lambda name: files[name].split("\n"))), marked)

    def test_a_moved_file_is_left_alone(self):
        out, _, _ = split(FUNCTION)
        self.assertEqual(split(out), (out, {}, []))

    def test_code_shared_by_both_bodies_is_not_moved(self):
        for text in (FUNCTION.replace("#endif\n}", "#endif\n    pB = 0;\n}"),
                     FUNCTION.replace("#ifndef CARPOCALYPSE2_MATCHING", "    before = 1;\n#ifndef CARPOCALYPSE2_MATCHING"),
                     FUNCTION.replace("        lea eax", "#elif 1\n        lea eax"),
                     FUNCTION.replace("// FUNCTION: CARMA2_HW 0x00401AB0\n", "")):
            self.assertEqual(split(text), (text, {}, []))

    def test_join_rejects_different_signatures(self):
        out, files, _ = split(FUNCTION)
        with self.assertRaises(AssertionError):
            ex.join(out.replace("int pB", "long pB").split("\n"), lambda name: files[name].split("\n"))


class Repository(unittest.TestCase):
    """The state of src/original."""

    def test_nothing_is_left_to_move(self):
        kept = {}
        for path in ex.sources([ex.ORIGINAL]):
            _, files, kept_here = ex.split(path, ex.read(path)[0])
            self.assertFalse(files, "run scripts/extract_asm.py on " + path)
            if kept_here:
                kept[ex.inside_original(path)] = sorted(kept_here)
        self.assertEqual(kept, {source: sorted(names.split()) for source, names in ex.KEEP.items()})

    def test_every_assembly_file_belongs_to_one_source(self):
        included = []
        for path in ex.sources([ex.ORIGINAL]):
            lines = ex.read(path)[0]
            ex.join(lines)  # checks that the signatures agree and that every file exists
            for name in ex.INCLUDE.findall("\n".join(lines)):
                self.assertEqual(os.path.dirname(name), "asm/" + ex.inside_original(path)[:-2])
                included.append(name)
        present = [ex.inside_original(os.path.join(folder, name))
                   for folder, _, names in os.walk(os.path.join(ex.ORIGINAL, "asm")) for name in names if name.endswith(".c")]
        self.assertGreater(len(present), 1000)
        self.assertEqual(sorted(included), sorted(present))


if __name__ == "__main__":
    unittest.main()
