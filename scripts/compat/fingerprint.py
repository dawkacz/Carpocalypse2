#!/usr/bin/env python3
"""Structural fingerprint of a game DATA tree, to keep the synthetic test data in the original formats.

``scan`` walks a DATA tree (and the files inside its .TWT packs) and records, per file extension, which
container format the files use and which structural features appear:

* BRender data files (models, materials, pixelmaps, actors): the chunk ids, FILE_INFO types and
  pixelmap types used, after checking the chunk list is well formed and ends with an END chunk;
* TIFF images: the sample layout (bits, samples per pixel, photometric, compression, planar);
* .TWT packs: that the directory and sizes are consistent;
* text and other binary files: only their kind.

The fingerprint holds no content from the files (no names inside them, no pixels, no text), only
format features and counts, so a fingerprint of the original game data can be committed and used by CI.

``compare`` checks a fingerprint (normally the synthetic data's) against a reference (normally the
original data's) and reports every format or feature the first uses that the reference never does,
e.g. a text file where the original has a BRender actor, or a chunk the original files never contain.
Such a file may still load in the port, but the original game, or a port change that follows it more
closely, can reject it, so the generator must not rely on it.

Examples::

    python3 scripts/compat/fingerprint.py scan path/to/original/DATA --out scripts/compat/original_fingerprint.json
    python3 scripts/compat/fingerprint.py scan build/testdata/DATA --out synthetic.json
    python3 scripts/compat/fingerprint.py compare synthetic.json scripts/compat/original_fingerprint.json

Exit status: 0 clean, 1 parse errors (scan) or differences (compare), 2 usage error.
"""

import argparse
import json
import os
import struct
import sys

FORMAT_VERSION = 1

BRENDER_MAGIC = struct.pack(">II", 0x12, 8)  # FILE_INFO chunk header, which DfFileIdentify checks
CHUNK_END = 0x00
CHUNK_FILE_INFO = 0x12
CHUNK_PIXELMAP = 0x3D
CHUNK_OLD_PIXELMAP = 0x03

TIFF_TAGS = {256: "width", 257: "height", 258: "bits", 259: "compression", 262: "photometric",
             277: "samples", 284: "planar", 320: "colormap"}
# Features that make up a TIFF "layout": the size is content, everything else is format.
TIFF_LAYOUT = ("bits", "samples", "photometric", "compression", "planar", "colormap")

TWT_ENTRY = struct.Struct("<I48sI")


class FormatError(Exception):
    """A file that claims a format but breaks its structure."""


def scan_brender(data):
    """Chunk ids, FILE_INFO types and pixelmap types of a BRender data file (big-endian chunk list)."""
    chunks, file_types, pixel_types = set(), set(), set()
    offset = 0
    ended = False
    while offset < len(data):
        if offset + 8 > len(data):
            raise FormatError("truncated chunk header at 0x%x" % offset)
        chunk_id, length = struct.unpack_from(">II", data, offset)
        payload = offset + 8
        if payload + length > len(data):
            raise FormatError("chunk 0x%x at 0x%x runs past the end of the file" % (chunk_id, offset))
        chunks.add(chunk_id)
        if chunk_id == CHUNK_FILE_INFO and length >= 4:
            file_types.add(struct.unpack_from(">I", data, payload)[0])
        elif chunk_id in (CHUNK_PIXELMAP, CHUNK_OLD_PIXELMAP) and length >= 1:
            pixel_types.add(data[payload])
        offset = payload + length
        if chunk_id == CHUNK_END:
            ended = True
            # The loader stops at END; trailing bytes are ignored by it, but note them as a feature.
            if offset != len(data):
                chunks.add("trailing-bytes")
            break
    if not ended:
        raise FormatError("no END chunk")
    return {"chunks": chunks, "file_types": file_types, "pixelmap_types": pixel_types}


def scan_tiff(data):
    """The sample layout of the first image in a TIFF file."""
    order = {b"II": "<", b"MM": ">"}[data[:2]]
    (ifd,) = struct.unpack_from(order + "I", data, 4)
    if ifd + 2 > len(data):
        raise FormatError("first IFD offset past the end of the file")
    (count,) = struct.unpack_from(order + "H", data, ifd)
    if ifd + 2 + count * 12 > len(data):
        raise FormatError("IFD runs past the end of the file")
    values = {}
    for i in range(count):
        tag, kind, n, value = struct.unpack_from(order + "HHII", data, ifd + 2 + i * 12)
        name = TIFF_TAGS.get(tag)
        if name is None:
            continue
        if name == "colormap":
            values[name] = 1
        elif name == "bits" and n > 1:
            values[name] = "x%d" % n  # per-sample list; the count is the layout feature
        elif kind == 3:  # SHORT, left-justified in the value field
            values[name] = (value & 0xFFFF) if order == "<" else (value >> 16)
        else:
            values[name] = value
    layout = " ".join("%s=%s" % (k, values.get(k, "-")) for k in TIFF_LAYOUT)
    return {"layouts": {layout}}


def split_twt(data):
    """(name, bytes) of each file in a .TWT pack, after checking its directory (see loading/packfile.c)."""
    if len(data) < 8:
        raise FormatError("too short for a pack header")
    size, count = struct.unpack_from("<II", data, 0)
    if size != len(data):
        raise FormatError("header size %d but the file has %d bytes" % (size, len(data)))
    offset = 8 + count * TWT_ENTRY.size
    if offset > len(data):
        raise FormatError("directory of %d entries runs past the end" % count)
    files = []
    for i in range(count):
        length, raw_name, _ = TWT_ENTRY.unpack_from(data, 8 + i * TWT_ENTRY.size)
        name = raw_name.split(b"\0", 1)[0].decode("latin-1")
        if offset + length > len(data):
            raise FormatError("member %d runs past the end" % i)
        files.append((name, data[offset:offset + length]))
        offset += (length + 3) & ~3
    return files


def looks_like_twt(data):
    return len(data) >= 8 and struct.unpack_from("<I", data, 0)[0] == len(data)


def looks_like_text(data):
    sample = data[:4096]
    return all(b in b"\t\r\n\x1a" or 32 <= b < 127 or b >= 128 for b in sample) and b"\0" not in sample


def classify(name, data):
    """(format, features) of one file; features maps feature name -> set."""
    if data.startswith(BRENDER_MAGIC):
        return "brender", scan_brender(data)
    if data[:4] in (b"II*\0", b"MM\0*"):
        return "tiff", scan_tiff(data)
    if name.upper().endswith(".TWT") and looks_like_twt(data):
        return "twt", {}
    if looks_like_text(data):
        return "text", {}
    return "binary", {}


class Fingerprint:
    """Per extension: file count, formats seen, and for each format the union of its features."""

    def __init__(self):
        self.kinds = {}
        self.errors = []

    def add(self, rel_path, data):
        ext = os.path.splitext(rel_path)[1].upper() or "(none)"
        try:
            fmt, features = classify(rel_path, data)
            members = split_twt(data) if fmt == "twt" else []
        except (FormatError, struct.error, KeyError) as e:
            self.errors.append({"path": rel_path, "error": str(e) or type(e).__name__})
            return
        entry = self.kinds.setdefault(ext, {"files": 0, "formats": {}})
        entry["files"] += 1
        merged = entry["formats"].setdefault(fmt, {})
        for key, values in features.items():
            merged.setdefault(key, set()).update(values)
        for member_name, member_data in members:
            self.add(rel_path + "/" + member_name, member_data)

    def to_json(self):
        def plain(values):
            return sorted(values, key=lambda v: (isinstance(v, str), v))
        kinds = {}
        for ext, entry in sorted(self.kinds.items()):
            kinds[ext] = {"files": entry["files"],
                          "formats": {fmt: {k: plain(v) for k, v in sorted(feats.items())}
                                      for fmt, feats in sorted(entry["formats"].items())}}
        return {"fingerprint_version": FORMAT_VERSION, "kinds": kinds, "errors": self.errors}


def scan(data_dir):
    fp = Fingerprint()
    for folder, dirs, files in os.walk(data_dir):
        dirs.sort()
        for name in sorted(files):
            path = os.path.join(folder, name)
            rel = os.path.relpath(path, data_dir).replace(os.sep, "/")
            with open(path, "rb") as f:
                fp.add(rel, f.read())
    return fp.to_json()


def compare(candidate, reference):
    """Findings for every format/feature of candidate that reference lacks. Each is (severity, text):
    'error' for a format or feature the original never uses, 'note' for an extension it does not have."""
    findings = []
    ref_kinds = reference.get("kinds", {})
    for err in candidate.get("errors", []):
        findings.append(("error", "%s does not parse: %s" % (err["path"], err["error"])))
    for ext, entry in sorted(candidate.get("kinds", {}).items()):
        ref = ref_kinds.get(ext)
        if ref is None:
            findings.append(("note", "%s files (%d) have no counterpart in the reference" % (ext, entry["files"])))
            continue
        for fmt, feats in sorted(entry["formats"].items()):
            ref_feats = ref["formats"].get(fmt)
            if ref_feats is None:
                findings.append(("error", "%s files are %s here, the reference has only %s"
                                 % (ext, fmt, ", ".join(sorted(ref["formats"])))))
                continue
            for key, values in sorted(feats.items()):
                extra = [v for v in values if v not in ref_feats.get(key, [])]
                if extra:
                    shown = ", ".join("0x%x" % v if isinstance(v, int) and key != "pixelmap_types" else str(v)
                                      for v in extra)
                    findings.append(("error", "%s (%s) uses %s %s that the reference never does"
                                     % (ext, fmt, key.replace("_", " "), shown)))
    return findings


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    sub = parser.add_subparsers(dest="command", required=True)
    p_scan = sub.add_parser("scan", help="fingerprint a DATA tree")
    p_scan.add_argument("data", help="the DATA folder")
    p_scan.add_argument("--out", help="write the fingerprint JSON here (default: stdout)")
    p_cmp = sub.add_parser("compare", help="check a fingerprint against a reference fingerprint")
    p_cmp.add_argument("candidate", help="fingerprint to check (e.g. the synthetic data's)")
    p_cmp.add_argument("reference", help="reference fingerprint (e.g. the original data's)")
    args = parser.parse_args(argv)

    if args.command == "scan":
        if not os.path.isdir(args.data):
            print("not a folder: %s" % args.data)
            return 2
        result = scan(args.data)
        text = json.dumps(result, indent=1) + "\n"
        if args.out:
            with open(args.out, "w", encoding="utf-8") as f:
                f.write(text)
            total = sum(k["files"] for k in result["kinds"].values())
            print("%d files, %d extensions, %d parse error(s) -> %s"
                  % (total, len(result["kinds"]), len(result["errors"]), args.out))
        else:
            sys.stdout.write(text)
        for err in result["errors"]:
            print("parse error: %s: %s" % (err["path"], err["error"]), file=sys.stderr)
        return 1 if result["errors"] else 0

    with open(args.candidate, encoding="utf-8") as f:
        candidate = json.load(f)
    with open(args.reference, encoding="utf-8") as f:
        reference = json.load(f)
    findings = compare(candidate, reference)
    for severity, text in findings:
        print("%-5s %s" % (severity, text))
    errors = sum(1 for s, _ in findings if s == "error")
    print("%d difference(s), %d note(s)" % (errors, len(findings) - errors))
    return 1 if errors else 0


if __name__ == "__main__":
    sys.exit(main())
