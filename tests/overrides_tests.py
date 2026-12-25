"""Checks where the original game and our changes to it meet (ctest: overrides_tests).

src/overrides.h lists every original function that a mod or the port wraps, replaces or adds to. What this pins down:
  * Each entry has both of its lines, belongs to exactly one marked definition (`C2_FN(<name>)`) in src/original, and
    is defined by exactly one file in src/mods (in src/mods/devtools for C2_BY_DEVTOOLS, in src/port for C2_BY_PORT, in
    src/port/sdl3 for C2_BY_SDL3). A forgotten entry or mod would only fail in some builds: the classic build does not
    look at the mods, the exact build looks at neither.
  * What the developer tools define is listed as theirs, or the classic build that has only them would not link.
  * The same for each point inside a function of src/original or src/port where a mod acts (`C2_SEAM(<name>);`): one
    entry, and one file there that defines the function it calls.
  * src/original does not know about the mods: it includes none of their headers and never tests C2_MODS. The one way
    in is c2_fn.h, which the exact build stops before it reaches overrides.h.

Runs under plain Python 3: no game data, no compiler.
"""
import glob
import os
import re
import unittest

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
MARKER_HEADER = "src/original/include/c2_fn.h"


def sources(directory):
    """{path below the repository: text without comments} of the C files and headers below a directory."""
    found = {}
    for path in glob.glob(os.path.join(ROOT, directory, "**", "*.[ch]"), recursive=True):
        with open(path, encoding="latin-1") as handle:
            text = re.sub(r"/\*.*?\*/|//[^\n]*", "", handle.read(), flags=re.S)
        found[os.path.relpath(path, ROOT).replace(os.sep, "/")] = text
    return found


def definitions(name, files):
    """The files that define a function called exactly like that (a line that ends in an opening brace)."""
    pattern = re.compile(r"^\w[^\n;=]*[\s*]%s\s*\([^;{]*\)\s*\{" % re.escape(name), re.M)
    return [path for path, text in files.items() if pattern.search(text)]


class Overrides(unittest.TestCase):
    maxDiff = None

    @classmethod
    def setUpClass(cls):
        cls.original, cls.mods = sources("src/original"), sources("src/mods")
        tools = sources("src/mods/devtools")
        cls.side = {"MODS": {path: text for path, text in cls.mods.items() if path not in tools},
                    "DEVTOOLS": tools, "PORT": sources("src/port"), "SDL3": sources("src/port/sdl3")}
        cls.table = sources("src")["src/overrides.h"]
        cls.entries = re.findall(r"^#define C2_FN_(\w+) C2_BY_(MODS|DEVTOOLS|PORT|SDL3)\((\w+)\)$", cls.table, re.M)
        cls.marked = [(name, path) for path, text in cls.original.items() if path != MARKER_HEADER
                      for name in re.findall(r"\bC2_FN\((\w+)\)", text)]
        cls.seam_entries = re.findall(r"^#define C2_SEAM_(\w+) C2_IN_(MODS|DEVTOOLS|PORT)\((\w+)\([\w&*(), ]*\)\)$", cls.table, re.M)
        cls.seam_files = {path: text for path, text in {**cls.original, **cls.side["PORT"]}.items()
                          if path != MARKER_HEADER}
        cls.seams = [name for text in cls.seam_files.values()
                     for name in re.findall(r"^ +C2_SEAM\((\w+)\);$", text, re.M)]

    def test_the_table_and_the_markers_agree(self):
        names = [name for name, _, _ in self.entries]
        self.assertTrue(names)
        self.assertEqual(sorted(names), sorted(name for name, _ in self.marked))
        for name, side, stands_for in self.entries:
            self.assertEqual(name, stands_for)
            self.assertRegex(self.table, r"(?m)^\w[^\n;#]*\bC2_BY_%s\(%s\)\([^;]+\);$" % (side, name))
        # nothing escapes the pattern above
        self.assertEqual(len(re.findall(r"#define C2_FN_", self.table)), len(names))

    def test_the_marker_is_on_the_definition(self):
        for name, path in self.marked:
            self.assertRegex(self.original[path], r"(?m)^\w[^\n;=]*\bC2_FN\(%s\)\([^;{]*\)\s*\{" % name)

    def test_one_file_defines_each_function(self):
        for name, side, _ in self.entries:
            self.assertEqual(len(definitions(name, self.side[side])), 1, name)

    def test_the_table_and_the_seams_agree(self):
        self.assertTrue(self.seams)
        self.assertEqual(sorted(name for name, _, _ in self.seam_entries), sorted(self.seams))
        # nothing escapes the two patterns above
        self.assertEqual(len(re.findall(r"#define C2_SEAM_", self.table)), len(self.seams))
        self.assertEqual(sum(text.count("C2_SEAM(") for text in self.seam_files.values()), len(self.seams))
        for _, side, function in self.seam_entries:
            self.assertEqual(len(definitions(function, self.side[side])), 1, function)

    def test_the_original_does_not_know_the_mods(self):
        headers = {os.path.basename(path) for path in self.mods if path.endswith(".h")}
        for path, text in self.original.items():
            included = [os.path.basename(name) for name in re.findall(r'^\s*#\s*include\s+["<]([^">]+)', text, re.M)]
            self.assertFalse(headers.intersection(included), path)
            self.assertNotRegex(text, r"\bC2_(MODS|DEVTOOLS)\b", path)
            self.assertEqual("overrides.h" in included, path == MARKER_HEADER, path)


if __name__ == "__main__":
    unittest.main()
