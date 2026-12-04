#!/usr/bin/env python3
"""Unit tests for the original-data compatibility tools (fingerprint.py, check_original_data.py).

Plain unittest, no game data or game executable needed; run by CTest as compat_tests.
"""

import json
import os
import shutil
import stat
import struct
import sys
import tempfile
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import check_original_data  # noqa: E402
import fingerprint  # noqa: E402


def chunk(chunk_id, payload):
    return struct.pack(">II", chunk_id, len(payload)) + payload


def brender_file(*chunks, end=True):
    data = chunk(0x12, struct.pack(">II", 2, 2)) + b"".join(chunks)
    return data + (chunk(0x00, b"") if end else b"")


def twt_pack(members):
    """A .TWT pack: u32 size, u32 count, count * (u32 length, char name[48], u32), 4-aligned members."""
    head = b"".join(struct.pack("<I48sI", len(d), n.encode(), 0) for n, d in members)
    body = b"".join(d + b"\0" * (-len(d) % 4) for _, d in members)
    total = 8 + len(head) + len(body)
    return struct.pack("<II", total, len(members)) + head + body


def tiff_le(tags):
    """Little-endian TIFF whose first IFD has the given (tag, type, count, value) entries."""
    ifd = struct.pack("<H", len(tags)) + b"".join(struct.pack("<HHII", *t) for t in tags) + b"\0\0\0\0"
    return b"II*\0" + struct.pack("<I", 8) + ifd


class BrenderChunkTests(unittest.TestCase):
    """A BRender file is a chunk list starting with FILE_INFO and closed by END; lengths must fit."""

    def test_well_formed_file_records_chunks_and_pixelmap_type(self):
        data = brender_file(chunk(0x3D, b"\x03" + b"\0" * 13), chunk(0x21, b"\0" * 12))
        fmt, feats = fingerprint.classify("A.PIX", data)
        self.assertEqual(fmt, "brender")
        self.assertEqual(feats["chunks"], {0x00, 0x12, 0x21, 0x3D})
        self.assertEqual(feats["file_types"], {2})
        self.assertEqual(feats["pixelmap_types"], {3})

    def test_missing_end_is_an_error(self):
        with self.assertRaises(fingerprint.FormatError):
            fingerprint.scan_brender(brender_file(chunk(0x3D, b"\x03"), end=False))

    def test_chunk_length_one_short_is_an_error(self):
        # The port's DfStructSizeBinary bug: the length leaves out the identifier's NUL.
        good = chunk(0x3D, b"\x03" + b"\0" * 13)
        bad = struct.pack(">II", 0x3D, 13) + good[8:]
        # As in the engine-written shade tables, the pixels chunk follows, so the next header is misread.
        with self.assertRaises(fingerprint.FormatError):
            fingerprint.scan_brender(brender_file(bad, chunk(0x21, struct.pack(">II", 4096, 1) + b"\1" * 4096)))

    def test_trailing_bytes_after_end_are_a_feature(self):
        feats = fingerprint.scan_brender(brender_file() + b"xx")
        self.assertIn("trailing-bytes", feats["chunks"])


class PackAndTiffTests(unittest.TestCase):

    def test_twt_members_are_split_with_padding(self):
        pack = twt_pack([("A.TXT", b"abc"), ("B.DAT", b"12345")])
        self.assertEqual(fingerprint.split_twt(pack), [("A.TXT", b"abc"), ("B.DAT", b"12345")])

    def test_twt_size_mismatch_is_an_error(self):
        pack = twt_pack([("A.TXT", b"abc")]) + b"junk"
        with self.assertRaises(fingerprint.FormatError):
            fingerprint.split_twt(pack)

    def test_fingerprint_descends_into_packs(self):
        fp = fingerprint.Fingerprint()
        fp.add("RACES/X.TWT", twt_pack([("X.TXT", b"VERSION 1\r\n"), ("M.MAT", brender_file())]))
        kinds = fp.to_json()["kinds"]
        self.assertEqual(set(kinds), {".TWT", ".TXT", ".MAT"})
        self.assertIn("brender", kinds[".MAT"]["formats"])

    def test_tiff_layout_ignores_size(self):
        tags = [(256, 3, 1, 64), (257, 3, 1, 48), (258, 3, 1, 8), (259, 3, 1, 1), (262, 3, 1, 3), (277, 3, 1, 1)]
        layout = fingerprint.scan_tiff(tiff_le(tags))["layouts"]
        self.assertEqual(layout, {"bits=8 samples=1 photometric=3 compression=1 planar=- colormap=-"})

    def test_text_and_binary(self):
        self.assertEqual(fingerprint.classify("A.TXT", b"hello\r\n@enc\r\n")[0], "text")
        self.assertEqual(fingerprint.classify("A.FNT", b"\0\0\0\0\x05")[0], "binary")


class CompareTests(unittest.TestCase):
    """compare() reports formats and features the reference (original data) never uses."""

    def fp(self, files):
        f = fingerprint.Fingerprint()
        for path, data in files.items():
            f.add(path, data)
        return json.loads(json.dumps(f.to_json()))

    def test_identical_is_clean(self):
        a = self.fp({"M.MAT": brender_file(chunk(0x3C, b"x"))})
        self.assertEqual(fingerprint.compare(a, a), [])

    def test_text_where_original_has_brender(self):
        cand = self.fp({"ACTORS/PROG.ACT": b"i am fiddling\r\n"})
        ref = self.fp({"ACTORS/PROG.ACT": brender_file(chunk(0x23, b"x"))})
        findings = fingerprint.compare(cand, ref)
        self.assertEqual([s for s, _ in findings], ["error"])
        self.assertIn(".ACT files are text", findings[0][1])

    def test_extra_chunk_is_reported(self):
        cand = self.fp({"M.DAT": brender_file(chunk(0x36, b"x"), chunk(0x15, b"p"))})
        ref = self.fp({"M.DAT": brender_file(chunk(0x36, b"x"))})
        findings = fingerprint.compare(cand, ref)
        self.assertEqual(len(findings), 1)
        self.assertIn("0x15", findings[0][1])

    def test_subset_is_clean_and_unknown_extension_is_a_note(self):
        cand = self.fp({"M.DAT": brender_file(chunk(0x36, b"x")), "README.XYZ": b"hi"})
        ref = self.fp({"M.DAT": brender_file(chunk(0x36, b"x"), chunk(0x15, b"p"))})
        self.assertEqual([s for s, _ in fingerprint.compare(cand, ref)], ["note"])

    def test_parse_errors_are_errors(self):
        cand = self.fp({"M.DAT": brender_file(end=False)})
        self.assertEqual([s for s, _ in fingerprint.compare(cand, cand)], ["error"])


class RaceDiscoveryTests(unittest.TestCase):

    def setUp(self):
        self.root = tempfile.mkdtemp()
        self.data = os.path.join(self.root, "Data")  # casing differs from "DATA" on purpose
        os.makedirs(os.path.join(self.data, "RACES", "ALPHA"))
        open(os.path.join(self.data, "RACES", "ALPHA", "ALPHA.TXT"), "w").close()
        open(os.path.join(self.data, "RACES", "BETA.TWT"), "wb").close()
        open(os.path.join(self.data, "GENERAL.TXT"), "w").close()

    def tearDown(self):
        shutil.rmtree(self.root, ignore_errors=True)

    def test_data_folder_found_ignoring_case(self):
        self.assertEqual(check_original_data.find_data_dir(self.root), self.data)
        self.assertEqual(check_original_data.find_data_dir(self.data), self.data)

    def test_races_from_lists_in_order_without_duplicates(self):
        with open(os.path.join(self.data, "RACES.TXT"), "w") as f:
            f.write("0\n2\nFirst race\nalpha.txt\t\t// race file\nALPHA\nSecond\nGamma.TXT,x\nEND\n")
        with open(os.path.join(self.data, "netraces.txt"), "w") as f:
            f.write("Net\nALPHA.TXT\n")
        self.assertEqual(check_original_data.race_files_from_lists(self.data), ["alpha.txt", "Gamma.TXT"])

    def test_races_on_disk(self):
        self.assertEqual(check_original_data.race_files_on_disk(self.data), ["ALPHA.TXT", "BETA.TXT"])


@unittest.skipIf(os.name == "nt", "fake game is a shell script")
class StageTests(unittest.TestCase):
    """run_stage() passes only on exit 0 with the C2_CHECK marker and no fatal error in DIAGNOST.TXT."""

    def setUp(self):
        self.work = tempfile.mkdtemp()
        self.game = os.path.join(self.work, "fakegame.sh")

    def tearDown(self):
        shutil.rmtree(self.work, ignore_errors=True)

    def stage(self, script, timeout=20):
        with open(self.game, "w") as f:
            f.write("#!/bin/sh\n" + script + "\n")
        os.chmod(self.game, os.stat(self.game).st_mode | stat.S_IEXEC)
        return check_original_data.run_stage(self.game, self.work, "boot", {}, 10, timeout)

    def test_marker_and_exit_zero_pass(self):
        r = self.stage('echo "C2_CHECK: front end ran $C2_CHECK_FRAMES frames"; exit 0')
        self.assertTrue(r["ok"], r)
        self.assertIn("ran 10 frames", r["reason"])

    def test_fatal_error_fails_even_with_exit_zero(self):
        r = self.stage('echo "  1.0: FATAL ERROR: Can\'t open X" > DIAGNOST.TXT; echo "C2_CHECK: x"; exit 0')
        self.assertFalse(r["ok"])
        self.assertIn("Can't open X", r["reason"])

    def test_exit_zero_without_marker_fails(self):
        self.assertFalse(self.stage("exit 0")["ok"])

    def test_crash_fails(self):
        r = self.stage("kill -SEGV $$")
        self.assertFalse(r["ok"])
        self.assertIn("crashed", r["reason"])

    def test_hang_times_out(self):
        r = self.stage("sleep 5", timeout=1)
        self.assertFalse(r["ok"])
        self.assertIn("timed out", r["reason"])


class SafetyTests(unittest.TestCase):

    def setUp(self):
        self.root = tempfile.mkdtemp()
        os.makedirs(os.path.join(self.root, "DATA"))
        open(os.path.join(self.root, "DATA", "GENERAL.TXT"), "w").close()
        self.game = os.path.join(self.root, "game")
        open(self.game, "w").close()

    def tearDown(self):
        shutil.rmtree(self.root, ignore_errors=True)

    def test_no_data_skips(self):
        saved = os.environ.pop("C2_ORIGINAL_DATA", None)
        try:
            self.assertEqual(check_original_data.main(["--game", self.game]), check_original_data.SKIP)
        finally:
            if saved is not None:
                os.environ["C2_ORIGINAL_DATA"] = saved

    def test_scratch_folder_inside_the_data_is_refused(self):
        work = os.path.join(self.root, "DATA", "scratch")
        self.assertEqual(check_original_data.main(["--game", self.game, "--data", self.root, "--races", "none",
                                                   "--work", work]), 2)
        self.assertFalse(os.path.exists(work))


if __name__ == "__main__":
    unittest.main()
