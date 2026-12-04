"""Regression tests for the C-vs-asm bench generator, asm_extract.py.

Runs under ctest (asm_extract_tests) with plain Python 3: no game data, no capstone, no compiler.

What they pin down:
  * `--entry` thunks (CALL_ASM_<fn>) must clean the stack according to the callee's convention. The
    original BRender math is cdecl (bare `ret`): a thunk that only does `call ASM_X; ret` leaves the
    pushed arguments on the stack, so every call corrupts the cdecl caller's frame. Fastcall / stdcall
    asm (`ret 4n`) pops its own arguments and the thunk must not pop them a second time.
  * Every CALL_ASM_<fn> thunk in the committed asm_*.c benches agrees with its ASM_<fn> body.
  * A harvest (`--orig-from-benches`) that lacks an original address must fail loudly and write nothing,
    instead of copying zeros; contradicting harvests are reported with both files named.
"""
import glob
import os
import re
import subprocess
import sys
import tempfile
import unittest

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.abspath(os.path.join(HERE, "..", "..", ".."))
SCRIPTS = os.path.join(REPO, ".agents", "skills", "carpocalypse2-port-verification", "scripts")
sys.path.insert(0, SCRIPTS)
import asm_extract as ax  # noqa: E402


def asm(*lines):
    return ["    " + l for l in lines]


class RetOperands(unittest.TestCase):
    """ret_operands reads how many stack bytes each return pops."""

    def test_bare_and_sized_ret(self):
        self.assertEqual(ax.ret_operands(asm("mov eax, 1", "ret")), [0])
        self.assertEqual(ax.ret_operands(asm("ret 0x14", "ret 8", "ret")), [0x14, 8, 0])

    def test_emitted_ret(self):
        self.assertEqual(ax.ret_operands(asm("_emit 0xc3")), [0])
        self.assertEqual(ax.ret_operands(asm("_emit 0xc2", "_emit 0x0c", "_emit 0x00")), [12])
        # c3 inside another instruction's bytes is not a return
        self.assertEqual(ax.ret_operands(asm("_emit 0x8d", "_emit 0xc3")), [])


class EntryConvention(unittest.TestCase):
    """entry_convention decides whether the generated thunk or the asm pops the stack arguments."""

    def test_cdecl_is_inferred_from_bare_ret(self):
        self.assertEqual(ax.entry_convention("BrQuatMul", 3, asm("ret")), "cdecl")

    def test_callee_pops_is_inferred_from_sized_ret(self):
        self.assertEqual(ax.entry_convention("DistanceFromPlane", 4, asm("ret 0x10")), "callee")

    def test_no_stack_arguments_never_needs_cleanup(self):
        self.assertEqual(ax.entry_convention("FindNearestPed", 0, asm("ret")), "callee")

    def test_neighbouring_function_tail_does_not_flip_the_result(self):
        # FUN_004227a0's asm block ends with the code of the next original function (`ret 0x10`)
        body = asm("ret 0x14", "ret 0x14", "ret 0x10")
        self.assertEqual(ax.entry_convention("FUN_004227a0", 5, body), "callee")

    def test_wrong_argument_count_is_rejected(self):
        with self.assertRaises(SystemExit):
            ax.entry_convention("X", 3, asm("ret 8"))
        with self.assertRaises(SystemExit):
            ax.entry_convention("X", 0, asm("ret 8"))

    def test_unknown_return_shape_needs_an_explicit_convention(self):
        with self.assertRaises(SystemExit):
            ax.entry_convention("X", 2, asm("jmp other"))
        self.assertEqual(ax.entry_convention("X", 2, asm("jmp other"), "cdecl"), "cdecl")

    def test_forced_convention_must_agree_with_the_asm(self):
        with self.assertRaises(SystemExit):
            ax.entry_convention("X", 2, asm("ret 8"), "cdecl")
        with self.assertRaises(SystemExit):
            ax.entry_convention("X", 2, asm("ret"), "callee")


class Thunks(unittest.TestCase):
    """The generated CALL_ASM_<fn> text: stack cleanup after the call depends on the convention."""

    def thunk(self, name, n, body):
        text = "\n".join(ax.thunks([], ["%s=%d" % (name, n)], {name: body}))
        return [l.strip() for l in text.split("\n")]

    def test_cdecl_thunk_pops_its_pushed_arguments(self):
        t = self.thunk("BrQuatMul", 3, asm("ret"))
        i = t.index("call ASM_BrQuatMul")
        self.assertEqual(t[i + 1:i + 3], ["add esp, 12", "ret"])
        self.assertEqual(t.count("push dword ptr [esp + 20]"), 3)

    def test_callee_pops_thunk_leaves_the_stack_to_the_asm(self):
        t = self.thunk("DistanceFromPlane", 4, asm("ret 0x10"))
        i = t.index("call ASM_DistanceFromPlane")
        self.assertEqual(t[i + 1], "ret")
        self.assertFalse(any(l.startswith("add esp") for l in t))

    def test_explicit_suffix_overrides_inference(self):
        text = "\n".join(ax.thunks([], ["X=2:cdecl"], {"X": asm("jmp somewhere")}))
        self.assertIn("add esp, 8", text)

    def test_entry_without_extracted_asm_is_an_error(self):
        with self.assertRaises(SystemExit):
            ax.thunks([], ["Missing=1"], {})


class CommittedBenches(unittest.TestCase):
    """Every committed CALL_ASM_<fn> thunk must clean the stack the way ASM_<fn> returns."""

    THUNK = re.compile(r"__declspec\(naked\) \w+ CALL_ASM_(\w+)\(void\) \{\r?\n__asm \{\r?\n(.*?)\r?\n\}\r?\n\}", re.S)
    FUNC = r"__declspec\(naked\) void ASM_%s\(void\) \{\r?\n__asm \{\r?\n(.*?)\r?\n\}\r?\n\}"

    def test_thunks_agree_with_the_asm_they_call(self):
        checked = 0
        for path in sorted(glob.glob(os.path.join(HERE, "asm_*.c"))):
            src = open(path, encoding="latin-1").read()
            for m in self.THUNK.finditer(src):
                name, thunk = m.group(1), m.group(2).split("\n")
                f = re.search(self.FUNC % re.escape(name), src, re.S)
                if f is None:
                    continue
                # pushes between the ECX/EDX loads and the call = stack dwords; add esp after it = cdecl cleanup
                n = sum(1 for l in thunk if l.strip().startswith("push dword ptr [esp"))
                popped = sum(int(l.split(",")[1], 0) for l in thunk if re.match(r"\s*add esp, ", l))
                rets = ax.ret_operands(f.group(1).split("\n"))
                if n == 0 or not rets:
                    continue
                checked += 1
                where = "%s: CALL_ASM_%s (%d stack dwords, thunk pops %d, asm returns %s)" % (
                    os.path.basename(path), name, n, popped, rets)
                if popped:
                    self.assertEqual(popped, 4 * n, where)
                    self.assertIn(0, rets, where)
                    self.assertNotIn(4 * n, rets, where)
                else:
                    self.assertIn(4 * n, rets, where)
        self.assertGreater(checked, 50, "no committed bench thunks were found")


FAKE_SOURCE = """\
// FUNCTION: CARMA2_HW 0x00500000
C2_NAKED int C2_HOOK_CDECL BrFake(int a, int b) {
#ifndef CARPOCALYPSE2_MATCHING
    return a + b;
#else
    __asm {
        mov eax, dword ptr [esp + 4]
        add eax, dword ptr [esp + 8]
        fld dword ptr [gMatchFloat_00600010]
        ret
    }
#endif
}
"""


class EndToEnd(unittest.TestCase):
    """Runs asm_extract.py itself on a one-function source."""

    def run_extract(self, tmp, *extra):
        src = os.path.join(tmp, "fake.c")
        open(src, "w").write(FAKE_SOURCE)
        out = os.path.join(tmp, "asm_fake.c")
        cmd = [sys.executable, os.path.join(SCRIPTS, "asm_extract.py"), src, "BrFake", "--entry", "BrFake=2",
               "-o", out] + list(extra)
        return subprocess.run(cmd, capture_output=True, text=True), out

    def test_cdecl_entry_thunk_is_generated(self):
        with tempfile.TemporaryDirectory() as tmp:
            r, out = self.run_extract(tmp)
            self.assertEqual(r.returncode, 0, r.stderr)
            text = open(out, encoding="latin-1").read().replace("\r\n", "\n")
            self.assertRegex(text, r"call ASM_BrFake\n    add esp, 8\n    ret")

    def test_missing_harvest_aborts_without_writing_output(self):
        with tempfile.TemporaryDirectory() as tmp:
            empty = os.path.join(tmp, "bench.c")
            open(empty, "w").write("/* no ORIG_ windows */\n")
            r, out = self.run_extract(tmp, "--orig-from-benches", empty, "--orig-globals", "")
            self.assertNotEqual(r.returncode, 0)
            self.assertIn("0x600010", r.stderr)
            self.assertFalse(os.path.exists(out), "a bench with zero-filled constants must not be written")

    def test_gmatch_bytes_come_from_the_matching_globals_file(self):
        with tempfile.TemporaryDirectory() as tmp:
            glob_c = os.path.join(tmp, "matching_globals.c")
            open(glob_c, "w").write("const unsigned char gMatchFloat_00600010[4] = { 0x00, 0x00, 0x80, 0x3f };\n")
            bench = os.path.join(tmp, "bench.c")
            open(bench, "w").write("/* none */\n")
            r, out = self.run_extract(tmp, "--orig-from-benches", bench, "--orig-globals", glob_c)
            self.assertEqual(r.returncode, 0, r.stderr)
            text = open(out, encoding="latin-1").read()
            self.assertIn("ORIG_00600010", text)
            self.assertIn("0,0,128,63", text)

    def test_float_symbol_needs_all_four_bytes(self):
        with tempfile.TemporaryDirectory() as tmp:
            glob_c = os.path.join(tmp, "matching_globals.c")
            open(glob_c, "w").write("const unsigned char gMatchFloat_00600010[2] = { 0x00, 0x00 };\n")
            bench = os.path.join(tmp, "bench.c")
            open(bench, "w").write("/* none */\n")
            r, out = self.run_extract(tmp, "--orig-from-benches", bench, "--orig-globals", glob_c)
            self.assertNotEqual(r.returncode, 0)
            self.assertFalse(os.path.exists(out))


TABLE_SOURCE = """\
// FUNCTION: CARMA2_HW 0x00500000
C2_NAKED int C2_HOOK_CDECL BrRec(char* p) {
#ifndef CARPOCALYPSE2_MATCHING
    return 0;
#else
    __asm {
    L00500000:
        mov esi, dword ptr [esp + 4]
        mov al, byte ptr [esi + gMatchData_00600020]
        cmp al, 0
        je L00500010
        call L00500000
    L00500010:
        ret
    }
#endif
}
"""


class TableAndRecursion(unittest.TestCase):
    """Self-calls and register-indexed tables in the original asm."""

    def run_extract(self, tmp, *extra):
        src = os.path.join(tmp, "rec.c")
        open(src, "w").write(TABLE_SOURCE)
        glob_c = os.path.join(tmp, "matching_globals.c")
        open(glob_c, "w").write("const unsigned char gMatchData_00600020[4] = { 1, 2, 3, 4 };\n")
        bench = os.path.join(tmp, "bench.c")
        open(bench, "w").write("/* none */\n")
        out = os.path.join(tmp, "asm_rec.c")
        cmd = [sys.executable, os.path.join(SCRIPTS, "asm_extract.py"), src, "BrRec", "--entry", "BrRec=1",
               "--orig-from-benches", bench, "--orig-globals", glob_c, "-o", out] + list(extra)
        return subprocess.run(cmd, capture_output=True, text=True), out

    def test_self_call_targets_the_extracted_function_not_an_original_label(self):
        # clang's MS inline asm cannot resolve `call L<original address>` (the label is local to the
        # asm block), so a recursive call must become a call to ASM_<fn>.
        with tempfile.TemporaryDirectory() as tmp:
            r, out = self.run_extract(tmp)
            self.assertEqual(r.returncode, 0, r.stderr)
            text = open(out, encoding="latin-1").read()
            self.assertIn("call ASM_BrRec", text)
            self.assertNotIn("call L00500000", text)

    def test_indexed_read_of_a_partly_known_table_warns(self):
        with tempfile.TemporaryDirectory() as tmp:
            r, _ = self.run_extract(tmp)
            self.assertEqual(r.returncode, 0, r.stderr)
            self.assertIn("indexed read of the table at 0x600020", r.stderr)
            self.assertIn("only 4 bytes", r.stderr)

    def test_raw_symbol_replaces_the_table_and_silences_the_warning(self):
        with tempfile.TemporaryDirectory() as tmp:
            r, out = self.run_extract(tmp, "--raw", "0x600020=gFullTable+1")
            self.assertEqual(r.returncode, 0, r.stderr)
            self.assertNotIn("indexed read", r.stderr)
            text = open(out, encoding="latin-1").read()
            self.assertIn("[esi + gFullTable+1]", text)
            self.assertIn("extern char gFullTable[];", text)
            self.assertNotIn("ORIG_00600020", text)


EMIT_SOURCE = """\
// FUNCTION: CARMA2_HW 0x00500000
C2_NAKED int C2_HOOK_CDECL BrEmit(void) {
#ifndef CARPOCALYPSE2_MATCHING
    return 0;
#else
    __asm {
        fldz
        _emit 0xdc
        _emit 0x0d
        _emit 0x40
        _emit 0x00
        _emit 0x60
        _emit 0x00
        ret
    }
#endif
}
"""


def have_capstone():
    try:
        import capstone  # noqa: F401
        return True
    except ImportError:
        return False


@unittest.skipUnless(have_capstone(), "decoding _emit runs needs capstone")
class EmitRunAddresses(unittest.TestCase):
    """An original address hidden in an `_emit` run (`dc 0d 40 00 60 00` = fmul qword ptr [0x600040])."""

    def run_extract(self, tmp, *extra):
        src = os.path.join(tmp, "emit.c")
        open(src, "w").write(EMIT_SOURCE)
        bench = os.path.join(tmp, "bench.c")
        open(bench, "w").write("/* none */\n")
        out = os.path.join(tmp, "asm_emit.c")
        cmd = [sys.executable, os.path.join(SCRIPTS, "asm_extract.py"), src, "BrEmit", "--entry", "BrEmit=0",
               "--orig-from-benches", bench, "--orig-globals", "", "-o", out] + list(extra)
        return subprocess.run(cmd, capture_output=True, text=True), out

    def test_unharvested_address_aborts(self):
        with tempfile.TemporaryDirectory() as tmp:
            r, out = self.run_extract(tmp)
            self.assertNotEqual(r.returncode, 0)
            self.assertIn("0x600040", r.stderr)
            self.assertFalse(os.path.exists(out))

    def test_raw_mapping_names_the_address(self):
        # --raw is how a regen script names an address the harvest lacks; it must apply to decoded _emit
        # operands as it does to plain asm text.
        with tempfile.TemporaryDirectory() as tmp:
            r, out = self.run_extract(tmp, "--raw", "0x600040=gNativeDouble")
            self.assertEqual(r.returncode, 0, r.stderr)
            text = open(out, encoding="latin-1").read()
            self.assertIn("fmul qword ptr [gNativeDouble]", text)
            self.assertNotIn("0x600040", text)


RAW_MEMORY_SOURCE = FAKE_SOURCE.replace("        ret\n", "        mov edx, dword ptr [0x600030]\n        ret\n")


class RawOverridesCopiedBytes(unittest.TestCase):
    """--raw names the native symbol for an original address; it must win over a copy of the exe's bytes (and
    over a harvest that lacks the address) for plain memory operands too (EmitRunAddresses covers `_emit`
    operands), e.g. CRT variables such as _pctype whose exe bytes are a pointer that is meaningless natively."""

    def run_extract(self, tmp, source):
        src = os.path.join(tmp, "fake.c")
        open(src, "w").write(source)
        glob_c = os.path.join(tmp, "matching_globals.c")
        open(glob_c, "w").write("const unsigned char gMatchFloat_00600010[4] = { 0x00, 0x00, 0x80, 0x3f };\n")
        bench = os.path.join(tmp, "bench.c")
        open(bench, "w").write("/* none */\n")
        out = os.path.join(tmp, "asm_fake.c")
        cmd = [sys.executable, os.path.join(SCRIPTS, "asm_extract.py"), src, "BrFake", "--entry", "BrFake=2",
               "--orig-from-benches", bench, "--orig-globals", glob_c, "--raw", "0x600030=gNativeTable",
               "-o", out]
        return subprocess.run(cmd, capture_output=True, text=True), out

    def check(self, source):
        with tempfile.TemporaryDirectory() as tmp:
            r, out = self.run_extract(tmp, source)
            self.assertEqual(r.returncode, 0, r.stderr)
            text = open(out, encoding="latin-1").read()
            self.assertIn("[gNativeTable]", text)
            self.assertIn("extern char gNativeTable[];", text)
            self.assertNotIn("ORIG_00600030", text)

    def test_plain_memory_operand(self):
        self.check(RAW_MEMORY_SOURCE)


class WithoutCapstone(unittest.TestCase):
    """asm_extract must not need capstone unless a function has `_emit` runs (CI has no capstone)."""

    EMIT_SOURCE = FAKE_SOURCE.replace("        ret\n", "        _emit 0xdc\n        _emit 0x0d\n        _emit 0x10\n"
                                      "        _emit 0x00\n        _emit 0x60\n        _emit 0x00\n        ret\n")

    def run_blocked(self, tmp, source):
        """Runs the extractor with an importable `capstone` that always fails, as on a machine without it."""
        os.makedirs(os.path.join(tmp, "block"))
        with open(os.path.join(tmp, "block", "capstone.py"), "w") as f:
            f.write("raise ImportError('capstone blocked by the test')\n")
        src = os.path.join(tmp, "fake.c")
        with open(src, "w") as f:
            f.write(source)
        bench = os.path.join(tmp, "bench.c")
        with open(bench, "w") as f:
            f.write("/* none */\n")
        glob_c = os.path.join(tmp, "matching_globals.c")
        with open(glob_c, "w") as f:
            f.write("const unsigned char gMatchFloat_00600010[4] = { 0x00, 0x00, 0x80, 0x3f };\n")
        out = os.path.join(tmp, "asm_fake.c")
        env = dict(os.environ, PYTHONPATH=os.path.join(tmp, "block"))
        cmd = [sys.executable, os.path.join(SCRIPTS, "asm_extract.py"), src, "BrFake", "--entry", "BrFake=2",
               "--orig-from-benches", bench, "--orig-globals", glob_c, "-o", out]
        return subprocess.run(cmd, capture_output=True, text=True, env=env), out

    def test_asm_without_emit_runs_never_imports_capstone(self):
        with tempfile.TemporaryDirectory() as tmp:
            r, out = self.run_blocked(tmp, FAKE_SOURCE)
            self.assertEqual(r.returncode, 0, r.stderr)
            self.assertTrue(os.path.exists(out))

    def test_emit_runs_without_capstone_fail_with_a_clear_message(self):
        with tempfile.TemporaryDirectory() as tmp:
            r, out = self.run_blocked(tmp, self.EMIT_SOURCE)
            self.assertNotEqual(r.returncode, 0)
            self.assertIn("pip install capstone", r.stderr)
            self.assertNotIn("Traceback", r.stderr)
            self.assertFalse(os.path.exists(out))


class Harvest(unittest.TestCase):
    """HarvestedImage: window merging, contradictions and exclusion."""

    @staticmethod
    def window(path, va, data):
        """A bench holding one ORIG_ window: len(data) bytes centred on va, as asm_extract writes them."""
        open(path, "w").write("static const unsigned char ORIG_%08x[%d] = {%s};\n"
                              % (va, len(data), ",".join(str(b) for b in data)))

    def test_contradiction_names_both_files_and_suggests_exclusion(self):
        with tempfile.TemporaryDirectory() as tmp:
            good, bad = os.path.join(tmp, "asm_a.c"), os.path.join(tmp, "asm_b.c")
            self.window(good, 0x589000, [1] * 16)
            self.window(bad, 0x589000, [0] * 16)
            with self.assertRaises(SystemExit) as cm:
                ax.HarvestedImage([os.path.join(tmp, "asm_*.c")])
            msg = str(cm.exception)
            self.assertIn("asm_a.c", msg)
            self.assertIn("asm_b.c", msg)
            self.assertIn("--orig-exclude", msg)

    def test_excluded_bench_is_ignored(self):
        with tempfile.TemporaryDirectory() as tmp:
            good, bad = os.path.join(tmp, "asm_a.c"), os.path.join(tmp, "asm_b.c")
            self.window(good, 0x589000, [1] * 16)
            self.window(bad, 0x589000, [0] * 16)
            img = ax.HarvestedImage([os.path.join(tmp, "asm_*.c")], [bad])
            self.assertTrue(img.covered(0x589000, 8))
            self.assertEqual(img.bytes[0x589000], 1)

    def test_uncovered_address_is_recorded_not_zero_filled_silently(self):
        with tempfile.TemporaryDirectory() as tmp:
            good = os.path.join(tmp, "asm_a.c")
            self.window(good, 0x589000, [1] * 16)
            img = ax.HarvestedImage([good])
            img.require(0x589000, 8)
            self.assertFalse(img.missing)
            img.require(0x590000, 4)
            self.assertEqual(img.missing, {0x590000})

    def test_window_wider_than_the_harvest_is_not_covered(self):
        with tempfile.TemporaryDirectory() as tmp:
            good = os.path.join(tmp, "asm_a.c")
            self.window(good, 0x589008, [1] * 16)
            img = ax.HarvestedImage([good])
            self.assertTrue(img.covered(0x589008, 8))
            self.assertFalse(img.covered(0x589008 + 4, 8))


if __name__ == "__main__":
    unittest.main(verbosity=2)
