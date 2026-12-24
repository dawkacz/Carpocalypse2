"""Keeps our code out of src/original, the reimplemented 1998 game (ctest: original_only_tests).

What may not be there at all:
  * a header from src/port, src/mods or src/android. The one way to our changes is c2_fn.h (see overrides_tests.py);
  * SDL, a test for Android, or a look at the environment (getenv): a switch belongs to a mod or to the port.

What is still there is in original_only_list.txt, one line for each function and kind, with the number of places:
  * port      code that only the port compiles, next to what the exact build compiles. The C body of a function whose
              original assembly is next to it does not count: that is the reimplementation.
  * fix       a bug fix that the exact build leaves out (CARPOCALYPSE2_FIX_BUGS, and BRender's switches for the same).
  * platform  code that depends on the compiler, the operating system or the size of a pointer.
  * helper    a function without an address in an original program. Many are pieces that the original compiler inlined,
              or that nobody has found in the original yet. The rest is ours.

The list is there to get shorter. New code of ours goes to src/port or src/mods and attaches through src/overrides.h. If
something has to be in src/original, or a line of the list is done with, run

    python3 tests/original_only_tests.py --update

and commit the list, so that the review sees it. Not covered: a C body that does more than the original although nothing
marks it. Runs under plain Python 3: no game data, no compiler.
"""
import collections
import glob
import os
import re
import sys
import unittest

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
LIST = os.path.join(ROOT, "tests", "original_only_list.txt")

COMMENT = re.compile(r"/\*.*?\*/|//[^\n]*", re.S)
ADDRESS = re.compile(r"//\s*\w+:\s*\w+\s+0x[0-9a-fA-F]+")  # also the ones of BRender's D3D driver
DEFINITION = re.compile(r"^(?!(?:typedef|struct|enum|union|else)\b)[A-Za-z_][^\n;={}]*?[\s*](?:C2_FN\()?(\w+)\)?"
                        r"\s*\([^;{}]*\)\s*\{", re.M)
DIRECTIVE = re.compile(r"\s*#\s*(ifdef|ifndef|if|elif|else|endif)\b(.*)")
KINDS = (("port", re.compile(r"\bCARPOCALYPSE2_MATCHING\b")),
         ("fix", re.compile(r"\b\w*FIX_BUGS\b")),
         ("platform", re.compile(r"\b(?:_WIN32|CARPOCALYPSE2_PLATFORM_\w+|_MSC_VER|__GNUC__|__clang__|__vita__|"
                                 r"__linux__|__APPLE__|UINTPTR_MAX|_M_\w+|__i386__|__x86_64__)\b")))


def without_comments(text):
    """The text with nothing where the comments were, on as many lines."""
    return COMMENT.sub(lambda match: "\n" * match.group().count("\n") or " ", text)


def sources(directory):
    """{path below the directory: text} of its C files and headers, without the original assembly."""
    found = {}
    for path in glob.glob(os.path.join(ROOT, directory, "**", "*.*"), recursive=True):
        name = os.path.relpath(path, os.path.join(ROOT, directory)).replace(os.sep, "/")
        if name.endswith((".c", ".h", ".inl")) and not name.startswith("asm/"):
            with open(path, encoding="latin-1") as handle:
                found[name] = handle.read()
    return found


def functions(text, code):
    """(first line, last line, name, has an address) of each function; code is the text without comments. The address is
    in a comment right above, perhaps with more comment between."""
    lines, code_lines, found = text.split("\n"), code.split("\n"), []
    for match in DEFINITION.finditer(code):
        first = last = code.count("\n", 0, match.start())
        while last + 1 < len(code_lines) and not code_lines[last].startswith("}"):
            last += 1
        above = first - 1
        while above >= 0 and not code_lines[above].strip() and lines[above].strip() and not ADDRESS.search(lines[above]):
            above -= 1
        found.append((first, last, match.group(1), above >= 0 and bool(ADDRESS.search(lines[above]))))
    return found


def conditionals(code):
    """(line, condition, branches) of each #if in the text; a branch is (condition, its text)."""
    lines, open_ones, found = code.split("\n"), [], []
    for number, line in enumerate(lines):
        match = DIRECTIVE.match(line)
        if not match:
            continue
        word, condition = match.group(1), match.group(2).strip()
        if word in ("if", "ifdef", "ifndef"):
            open_ones.append((number, [(word + " " + condition, number + 1)]))
            continue
        start, branches = open_ones[-1]
        branches[-1] += (number,)
        if word == "endif":
            open_ones.pop()
            found.append((start, branches[0][0], [(c, "\n".join(lines[a:b])) for c, a, b in branches]))
        else:
            branches.append((word + " " + condition, number + 1))
    return found


def kind_of(condition, branches):
    """Which kind of the list a conditional is, or None when it says nothing about our code."""
    for kind, names in KINDS:
        if names.search(condition):
            break
    else:
        return None
    if kind == "port":
        texts = [text for _, text in branches] + [""]
        ours = texts[0] if condition.startswith("ifndef") or "!defined(CARPOCALYPSE2_MATCHING)" in condition else texts[1]
        if not ours.strip() or any("__asm" in text for text in texts):
            return None
    return kind


def inventory(files):
    """The lines of the list for these sources ({path: text}), kind by kind."""
    count = collections.Counter()
    for path, text in files.items():
        code = without_comments(text)
        defined = functions(text, code)
        for line, condition, branches in conditionals(code):
            kind = kind_of(condition, branches)
            if kind:
                inside = [name for first, last, name, _ in defined if first <= line <= last]
                count[(kind, path, inside[-1] if inside else "-")] += 1
        for name in {name for _, _, name, address in defined if not address}:
            count[("helper", path, name)] = 1
    order = [kind for kind, _ in KINDS] + ["helper"]
    return ["%s %s %s%s" % (kind, path, name, "" if kind == "helper" else " %d" % n)
            for (kind, path, name), n in sorted(count.items(), key=lambda item: (order.index(item[0][0]), item[0]))]


def read_list():
    with open(LIST) as handle:
        return [line for line in handle.read().splitlines() if line and not line.startswith("#")]


class OriginalOnly(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.files = sources("src/original")
        cls.code = {path: without_comments(text) for path, text in cls.files.items()}

    def test_no_header_of_ours(self):
        """Invariant: src/original builds without src/port, src/mods and src/android on the include path."""
        unused = {"brender/drivers/d3d/match.c": {"drv.h", "shortcut.h"}}  # inside #if 0
        ours = {os.path.basename(path) for side in ("port", "mods", "android") for path in sources("src/" + side)}
        ours -= {os.path.basename(path) for path in self.files}
        for path, code in self.code.items():
            for name in re.findall(r'^\s*#\s*include\s+["<]([^">]+)', code, re.M):
                of_ours = os.path.basename(name) in ours or {"port", "mods", "android"} & set(name.split("/"))
                self.assertFalse(of_ours and name not in unused.get(path, ()), "%s includes %s" % (path, name))

    def test_no_sdl_no_android_no_environment(self):
        """Invariant: the game reaches the platform through platform.h, and has no switches in the environment. BRender's
        own BrGetEnv (0x0053f240) is the original's."""
        for path, code in self.code.items():
            if path == "brender/core/std/brstdlib.c":
                code = code.replace("    return getenv(name);", "", 1)
            found = re.search(r"\bSDL_\w+|<SDL|\b__ANDROID__\b|\bgetenv\b", code)
            self.assertIsNone(found, "%s: %s" % (path, found and found.group()))

    def test_the_list_says_what_is_there(self):
        """Invariant: nothing of ours comes into src/original unseen, and what has left it leaves the list too."""
        listed, there = set(read_list()), set(inventory(self.files))
        new, gone = sorted(there - listed), sorted(listed - there)
        self.assertFalse(new or gone, "\nin src/original but not in tests/original_only_list.txt:\n  %s\n"
                         "in the list but not in src/original any more:\n  %s\n"
                         "New code of ours belongs to src/port or src/mods, see the top of %s. Otherwise update "
                         "the list:\n  python3 tests/original_only_tests.py --update"
                         % ("\n  ".join(new) or "-", "\n  ".join(gone) or "-", os.path.basename(__file__)))


class Scanner(unittest.TestCase):
    """The scanner sees what it should: otherwise the list could be right by accident."""

    def lines(self, text):
        return inventory({"a.c": text})

    def test_every_address_has_its_function(self):
        for path, text in sources("src/original").items():
            if not path.endswith(".c"):
                continue
            code = without_comments(text)
            lines, first_lines = code.split("\n"), {first for first, _, _, _ in functions(text, code)}
            for number, line in enumerate(text.split("\n")):
                if re.match(r"\s*// (?:FUNCTION|UNLABELED): CARMA2_", line):
                    while number + 1 < len(lines) and not lines[number].strip():
                        number += 1
                    self.assertIn(number, first_lines, "%s:%d" % (path, number + 1))

    def test_functions(self):
        self.assertEqual(self.lines("// FUNCTION: CARMA2_HW 0x00401000\nvoid C2_HOOK_FASTCALL Known(int a) {\n}\n"), [])
        self.assertEqual(self.lines("// FUNCTION: CARMA2_HW 0x00401000\n// a word on it\nint Known(void) {\n}\n"), [])
        self.assertEqual(self.lines("// FUNCTION: CARMA2_HW 0x00401000\nint C2_FN(Known)(void) {\n}\n"), [])
        self.assertEqual(self.lines("// FUNCTION: CARMA2_HW 0x00401000\nvoid Known(void) {\n}\n\nstatic int* Ours(\n"
                                    "        int (*cb)(int), int b) {\n    if (b) {\n    }\n}\n"), ["helper a.c Ours"])
        self.assertEqual(self.lines("int NotHere(void);\nstruct tHere {\n    int a;\n};\nint g[] = {\n    1\n};\n"), [])

    def test_port_code(self):
        body = "// FUNCTION: CARMA2_HW 0x00401000\nvoid F(void) {\n%s\n}\n"
        self.assertEqual(self.lines(body % "#ifndef CARPOCALYPSE2_MATCHING\n    Ours();\n#endif"), ["port a.c F 1"])
        self.assertEqual(self.lines(body % "#ifdef CARPOCALYPSE2_MATCHING\n    Exact();\n#else\n    Ours();\n#endif"),
                         ["port a.c F 1"])
        self.assertEqual(self.lines(body % "#ifdef CARPOCALYPSE2_MATCHING\n    Exact();\n#endif"), [])
        self.assertEqual(self.lines(body % "#ifndef CARPOCALYPSE2_MATCHING\n    /* only a word */\n#endif"), [])
        self.assertEqual(self.lines(body % "#ifndef CARPOCALYPSE2_MATCHING\n    C();\n#else\n    __asm {}\n#endif"), [])
        self.assertEqual(self.lines("#if !defined(CARPOCALYPSE2_MATCHING)\nint gOurs;\n#endif\n"), ["port a.c - 1"])

    def test_fixes_and_platforms(self):
        text = ("// FUNCTION: CARMA2_HW 0x00401000\nvoid F(void) {\n#ifdef CARPOCALYPSE2_FIX_BUGS\n    a = 0;\n#endif\n"
                "#if defined(BRENDER_FIX_BUGS)\n    b = 0;\n#endif\n#ifdef _WIN32\n    W();\n#else\n    X();\n#endif\n"
                "#if 0\n    N();\n#endif\n}\n")
        self.assertEqual(self.lines(text), ["fix a.c F 2", "platform a.c F 1"])


if __name__ == "__main__":
    if sys.argv[1:] == ["--update"]:
        lines = inventory(sources("src/original"))
        with open(LIST, "w", newline="\n") as handle:
            handle.write("# What is in src/original but not from the original game, or not known to be. Written by\n"
                         "# tests/original_only_tests.py --update; that file says what the kinds mean.\n")
            handle.write("\n".join(lines) + "\n")
        print("%d lines" % len(lines))
    else:
        unittest.main()
