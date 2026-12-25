"""Checks how the shaders of the hardware renderers are put together (ctest: shaders_tests).

cmake/FilterShader.cmake makes the SDL3 GPU renderer's shaders from src/port/render/commonrend/*.glsl. What the mods add is in
src/mods/*.glsl. What this pins down:
  * Which lines the script keeps: those of the wanted renderer, and those of the mods only when it is told their folder.
  * Without the mods, as in the classic build, a shader has nothing of theirs in it.
  * Both stages, and the C code that fills it, agree on the block of data about each draw. Nothing else would tell: a
    shader with other ideas about it runs, and draws nonsense.

Runs under plain Python 3 with CMake: python3 tests/shaders_tests.py [the cmake to use]. No shader compiler.
"""
import os
import re
import subprocess
import sys
import tempfile
import unittest

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
SHADERS = os.path.join(ROOT, "src/port/render/commonrend")
MODS = os.path.join(ROOT, "src/mods")
CMAKE = "cmake"

# C type -> GLSL type, and what std140 aligns it to.
TYPES = {"br_matrix4": ("mat4", 16), "br_vector4": ("vec4", 16), "float": ("float", 4), "uint32_t": ("uint", 4)}


def read(path):
    with open(path, encoding="utf-8") as handle:
        return handle.read()


def without_comments(text):
    return re.sub(r"/\*.*?\*/|//[^\n]*", "", text, flags=re.S)


def filtered(path, mods=""):
    """The shader that the script makes of the file at `path` for the SDL3 GPU renderer."""
    with tempfile.TemporaryDirectory() as folder:
        out = os.path.join(folder, "out.glsl")
        subprocess.run([CMAKE, "-DINPUT=" + path, "-DOUTPUT=" + out, "-DKEEP=SDL3GPU", "-DMODS=" + mods, "-P",
                        os.path.join(ROOT, "cmake/FilterShader.cmake")], check=True)
        return read(out)


def filtered_text(text, files=None):
    """The same for a shader given as text, with the mods' files as {name: text} (None: no mods)."""
    with tempfile.TemporaryDirectory() as folder:
        for name, content in {"in.glsl": text, **(files or {})}.items():
            path = os.path.join(folder, name)
            os.makedirs(os.path.dirname(path), exist_ok=True)
            with open(path, "w", encoding="utf-8", newline="") as handle:
                handle.write(content)
        return filtered(os.path.join(folder, "in.glsl"), folder if files is not None else "")


def block(shader, name):
    """[(type, name)] of a uniform block in a filtered shader."""
    body = re.search(r"uniform %s\s*\{(.*?)\};" % name, without_comments(shader), re.S).group(1)
    return re.findall(r"^\s*(\w+) (\w+)(?:\[\w+\])?;", body, re.M)


def struct(path, name):
    """[(alignment, type, name)] of a struct in a C header."""
    body = re.search(r"typedef struct %s \{(.*?)\n\} %s;" % (name, name), without_comments(read(path)), re.S).group(1)
    return [(int(align), kind, field)
            for align, kind, field in re.findall(r"^\s*alignas\((\d+)\) (?:unsigned )?(\w+) (\w+)(?:\[\w+\])?;", body, re.M)]


class Filter(unittest.TestCase):
    maxDiff = None

    def test_keeps_the_lines_of_one_renderer(self):
        text = "all\n##ifdef SDL3GPU\nours\n##endif\n##ifdef GL_ES\ntheirs\n##else\nnot theirs\n##endif\nend\n"
        self.assertEqual(filtered_text(text), "all\nours\nnot theirs\nend\n")

    def test_leaves_lines_alone(self):
        text = "#define A(x) \\\n    (x; y)\n\n#ifdef B\n  c[1];\n#endif\n"
        self.assertEqual(filtered_text(text), text)
        self.assertEqual(filtered_text(text.replace("\n", "\r\n")), text)

    def test_adds_the_mods_when_told_where_they_are(self):
        text = "one\n##ifdef MODS\n##include \"a.glsl\"\nthree\n##else\nnone\n##endif\nfour\n"
        files = {"a.glsl": "##include \"b/b.glsl\"\ntwo\n", "b/b.glsl": "b\n##ifdef GL_ES\nno\n##endif\n"}
        self.assertEqual(filtered_text(text, files), "one\nb\ntwo\nthree\nfour\n")
        self.assertEqual(filtered_text(text), "one\nnone\nfour\n")


class Shaders(unittest.TestCase):
    maxDiff = None

    @classmethod
    def setUpClass(cls):
        paths = [os.path.join(SHADERS, "brender.%s.glsl" % stage) for stage in ("vert", "frag")]
        cls.classic = [filtered(path) for path in paths]
        cls.modded = [filtered(path, MODS) for path in paths]

    def test_no_marker_is_left(self):
        for shader in self.classic + self.modded:
            self.assertNotIn("##", shader)
            self.assertTrue(shader.startswith("#version 450\n"))

    def test_the_classic_shaders_have_nothing_of_the_mods(self):
        fields = [name for _, _, name in struct(os.path.join(MODS, "gpu_model_data.h"), "shader_data_mods")]
        for shader in self.classic:
            self.assertEqual([name for name in fields if re.search(r"\b%s\b" % name, shader)], [])
            self.assertEqual(len(re.findall(r"\bsampler2D\w* \w+;", shader)), 1 if "main_texture" in shader else 0)

    def test_the_stages_agree(self):
        for vertex, fragment in (self.classic, self.modded):
            for name in ("br_model_state", "br_scene_state"):
                self.assertEqual(block(vertex, name), block(fragment, name))

    def test_c_agrees(self):
        model = struct(os.path.join(SHADERS, "shader_data.h"), "shader_data_model")
        mods = struct(os.path.join(MODS, "gpu_model_data.h"), "shader_data_mods")
        self.assertEqual(model.pop(), (16, "char", "mods"))
        for align, kind, name in model + mods:
            self.assertEqual(align, TYPES[kind][1], name)
        # The renderer's own part has other names here and there (environment_matrix is environment in GLSL), and switches that
        # are bool or int in GLSL, which are as large as uint. The mods' part is the same to the letter.
        types = [TYPES[kind][0] for _, kind, _ in model]
        self.assertEqual([re.sub("^(bool|int)$", "uint", kind) for kind, _ in block(self.classic[0], "br_model_state")], types)
        self.assertEqual(block(self.modded[0], "br_model_state")[len(model):],
                         [(TYPES[kind][0], name) for _, kind, name in mods])
        self.assertEqual(mods[0][:2], (16, "br_matrix4"), "the mods' part starts on a multiple of 16 in C")


if __name__ == "__main__":
    if len(sys.argv) > 1 and not sys.argv[1].startswith("-"):
        CMAKE = sys.argv.pop(1)
    unittest.main()
