"""The pedestrians: their models from ``assets/peds/``, their moves, and what the game reads about them.

``scripts/testdata/blender/peds/build.py`` models eight people and bakes one picture for each. All of them have the
same bones, so they share one form file and one set of moves; the joints are where each body has them. Here the OBJ
files become the game's models, and the moves are worked out from poses. Needs only the standard library.

Poses are degrees per bone, seen from the person: ``pitch`` swings the far end of a limb to the front, or leans the
trunk and the head to the front; ``out`` lifts a limb away from the body; ``turn`` turns to the person's left.
"""
import functools
import math
import os
import struct

import brfile
from datatree import v
from lakeside.assets import write_texture

REPO_ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
ASSETS = os.path.join(REPO_ROOT, "assets", "peds")

# Units per metre (1 unit = 6.9 m).
METRE = 1 / 6.9
PEOPLE = ("CLERK", "SUMMER", "BUILDER", "JOGGER", "GRANNY", "FARMER", "TOURIST", "PUNK")
FORM, MOVES, VOICES = "PEOPLE", "PEOPLE", "PEOPLE"

# (bone, parent, mass in kg). The pelvis is the root, and the engine stands its origin on the ground.
BONES = (
    ("PELVIS", -1, 16), ("TORSO", 0, 26), ("HEAD", 1, 6),
    ("LARM", 1, 2), ("LFORE", 3, 2), ("RARM", 1, 2), ("RFORE", 5, 2),
    ("LLEG", 0, 8), ("LSHIN", 7, 4), ("RLEG", 0, 8), ("RSHIN", 9, 4),
)
NAMES = tuple(b[0] for b in BONES)
HEAD_BONE = NAMES.index("HEAD")
LIMBS = NAMES[3:]


# --- moves --------------------------------------------------------------------

def _mul(a, b):
    return [[sum(a[i][k] * b[k][j] for k in range(3)) for j in range(3)] for i in range(3)]


def bone_matrix(bone, pitch=0.0, out=0.0, turn=0.0):
    """Rotation rows of a bone in 3D Studio axes (x to the person's left, y to the back, z up), as moves store them."""
    p, o, t = (math.radians(q) for q in (pitch, out, turn))
    if bone in LIMBS:               # a limb hangs down: its far end goes the other way
        p = -p
    o = -o if bone[0] == "L" else o
    rx = [[1, 0, 0], [0, math.cos(p), math.sin(p)], [0, -math.sin(p), math.cos(p)]]
    ry = [[math.cos(o), 0, -math.sin(o)], [0, 1, 0], [math.sin(o), 0, math.cos(o)]]
    rz = [[math.cos(t), math.sin(t), 0], [-math.sin(t), math.cos(t), 0], [0, 0, 1]]
    return _mul(_mul(rx, ry), rz)


def _both(left, right=None):
    """Bones L... and R... of a pose from two dicts without the letter."""
    right = left if right is None else right
    return {**{"L" + k: q for k, q in left.items()}, **{"R" + k: q for k, q in right.items()}}


def _stride(phase, swing, lift, knee, bend, arm, elbow, out, elbow_swing=8.0):
    """Leg and the arm of the other side at ``phase`` (radians) of a step. A knee bends while its leg comes forward."""
    s, c = math.sin(phase), math.cos(phase - 0.25)
    leg = {"LEG": dict(pitch=lift + swing * s), "SHIN": dict(pitch=-(knee + bend * max(0.0, c) ** 1.4))}
    across = {"ARM": dict(pitch=arm * s, out=out), "FORE": dict(pitch=elbow + elbow_swing * s)}
    return leg, across


def _gait(f, n, lean, twist, nod=0.0, **step):
    """One picture of a walk or run whose cycle is ``n`` frames long."""
    a = 2 * math.pi * f / n
    leg_l, arm_r = _stride(a, **step)
    leg_r, arm_l = _stride(a + math.pi, **step)
    pose = _both({**leg_l, **arm_l}, {**leg_r, **arm_r})
    s = math.sin(a)
    pose.update(PELVIS=dict(pitch=lean * 0.3, turn=-0.5 * twist * s, out=1.5 * math.cos(a)),
                TORSO=dict(pitch=lean * 0.7, turn=1.5 * twist * s, out=-2.0 * math.cos(a)),
                HEAD=dict(pitch=-lean * 0.6 + nod * math.cos(2 * a), turn=-twist * s))
    return pose


def walk(f, n):
    return _gait(f, n, lean=3, twist=5, nod=1.5, swing=26, lift=5, knee=5, bend=48, arm=24, elbow=16, out=6)


def run(f, n):
    return _gait(f, n, lean=14, twist=9, nod=3, swing=44, lift=12, knee=16, bend=82, arm=46, elbow=82, out=9)


def panic(f, n):
    """Running with both arms up in the air."""
    pose = run(f, n)
    a = 2 * math.pi * f / n
    for side, k in (("L", 0.0), ("R", 1.9)):
        pose[side + "ARM"] = dict(pitch=150 + 14 * math.sin(a + k), out=24 + 10 * math.cos(2 * a + k))
        pose[side + "FORE"] = dict(pitch=28 + 24 * math.sin(2 * a + k))
    pose["HEAD"] = dict(pitch=-10, turn=16 * math.sin(a))
    return pose


def idle(f, n):
    """Standing about: the weight goes from one leg to the other, a look to each side."""
    a = 2 * math.pi * f / n
    s = math.sin(a)
    pose = _both({"LEG": dict(pitch=2 + 2 * s, out=3 - 2 * s), "SHIN": dict(pitch=-4 - 5 * max(0, s)), "ARM": dict(pitch=3 + 3 * s, out=7), "FORE": dict(pitch=14 + 4 * s)},
                 {"LEG": dict(pitch=2 - 2 * s, out=3 + 2 * s), "SHIN": dict(pitch=-4 - 5 * max(0, -s)), "ARM": dict(pitch=3 - 3 * s, out=7), "FORE": dict(pitch=14 - 4 * s)})
    look = math.sin(a + 0.6)
    pose.update(PELVIS=dict(out=2 * s), TORSO=dict(pitch=2, out=-3 * s, turn=6 * look), HEAD=dict(pitch=2 * math.cos(2 * a), turn=34 * look * abs(look)))
    return pose


def flail(f, n):
    """Through the air: arms and legs row about."""
    a = 2 * math.pi * f / n

    def side(k):
        return {"ARM": dict(pitch=95 + 60 * math.sin(a + k), out=40 + 20 * math.cos(a + k)), "FORE": dict(pitch=45 + 30 * math.sin(a + k + 1)),
                "LEG": dict(pitch=18 + 34 * math.sin(a + k + 2), out=10), "SHIN": dict(pitch=-45 - 30 * math.cos(a + k + 2))}
    pose = _both(side(0.0), side(2.6))
    pose.update(PELVIS=dict(pitch=6 * math.sin(a)), TORSO=dict(pitch=-8 + 8 * math.sin(a), turn=8 * math.cos(a)), HEAD=dict(pitch=-12 + 8 * math.cos(a)))
    return pose


def limp(f, n):
    """Lying: nothing holds the limbs. The physics turns the whole body."""
    pose = _both({"ARM": dict(pitch=24, out=52), "FORE": dict(pitch=36), "LEG": dict(pitch=8, out=9), "SHIN": dict(pitch=-14)},
                 {"ARM": dict(pitch=-12, out=28), "FORE": dict(pitch=62), "LEG": dict(pitch=30, out=15), "SHIN": dict(pitch=-52)})
    pose.update(PELVIS={}, TORSO=dict(pitch=5, out=6), HEAD=dict(pitch=8, turn=28))
    return pose


def _blend(a, b, t):
    """Between two poses, eased at both ends."""
    t = t * t * (3 - 2 * t)
    out = {}
    for bone in NAMES:
        p, q = a.get(bone, {}), b.get(bone, {})
        out[bone] = {k: p.get(k, 0.0) * (1 - t) + q.get(k, 0.0) * t for k in ("pitch", "out", "turn")}
    return out


def get_up(front):
    """From lying on the front (or on the back) over a crouch to the feet."""
    def pose(f, n):
        s = 1 if front else -1
        down = dict(limp(0, 1), PELVIS=dict(pitch=86 * s))
        push = _both({"ARM": dict(pitch=75 if front else -40, out=14), "FORE": dict(pitch=35 if front else 10), "LEG": dict(pitch=70, out=8), "SHIN": dict(pitch=-105)},
                     {"ARM": dict(pitch=70 if front else -46, out=14), "FORE": dict(pitch=30 if front else 14), "LEG": dict(pitch=35, out=8), "SHIN": dict(pitch=-80)})
        push.update(PELVIS=dict(pitch=40 * s), TORSO=dict(pitch=18 if front else 30), HEAD=dict(pitch=-20 if front else 14))
        t = f / (n - 1) * 2
        return _blend(down, push, t) if t <= 1 else _blend(push, run(0, 12), t - 1)
    return pose


# Every move that the game can end up at: the ones whose fallback in gPed_move_fsm (pedestrn.c) is -2, "core move
# missing", which is fatal. Every other number falls back to one of these. move: (pose, frames, frames per second,
# units per second to the front). The game moves the root by the difference from frame to frame.
MOVE_LIST = {
    0: (idle, 48, 12, 0.0),
    30: (walk, 16, 16, 0.2),
    40: (run, 12, 18, 0.4),
    72: (flail, 12, 18, 0.2),
    74: (flail, 12, 18, 0.2),
    80: (get_up(True), 14, 16, 0.0),
    81: (get_up(False), 14, 16, 0.0),
    91: (limp, 8, 10, 0.0),
    94: (limp, 8, 10, 0.0),
    95: (limp, 8, 10, 0.0),
    111: (run, 12, 18, 0.4),
    112: (panic, 12, 18, 0.4),
}


def move_file(move):
    """Bytes of one PEDS/MOVES animation, as ReadMove (pedestrn.c) reads it (little-endian): bone count, frame count,
    then per bone a 33-byte name and an empty S32-counted list, then per frame per bone a 4x3 matrix in 3D Studio axes
    (Flip3DStoBRaxes turns it into BRender's y up). Only the root's translation and each bone's rotation are used."""
    pose, frames, rate, speed = MOVE_LIST[move]
    out = struct.pack("<ii", len(BONES), frames)
    for name in NAMES:
        out += name.encode("ascii").ljust(33, b"\0") + struct.pack("<i", 0)
    for f in range(frames):
        now = pose(f, frames)
        for name in NAMES:
            m = bone_matrix(name, **now.get(name, {}))
            at = (0.0, -speed / rate * f, 0.0) if name == "PELVIS" else (0.0, 0.0, 0.0)
            out += struct.pack("<12f", *m[0], *m[1], *m[2], *at)
    return out


# --- models -------------------------------------------------------------------

@functools.lru_cache(maxsize=None)
def read(name):
    """({bone: (vertices, uvs, triangles)}, {bone: joint}) of one person, in metres."""
    bones, joints, base_v, base_t, bone = {}, {}, 0, 0, None
    points, coords = [], []
    with open(os.path.join(ASSETS, name.lower(), name.lower() + ".obj"), encoding="ascii") as f:
        for ln in f:
            word = ln.split()
            if word[:2] == ["#", "joint"]:
                joints[word[2]] = tuple(map(float, word[3:6]))
            elif word[0] == "o":
                base_v, base_t = base_v + len(points), base_t + len(coords)
                points, coords = [], []
                corners, verts, uvs, tris = {}, [], [], []
                bone = bones[word[1]] = (verts, uvs, tris)
            elif word[0] == "v":
                points.append(tuple(map(float, word[1:4])))
            elif word[0] == "vt":
                coords.append(tuple(map(float, word[1:3])))
            elif word[0] == "f":
                tri = []
                for c in word[1:4]:
                    if c not in corners:
                        a, b = map(int, c.split("/"))
                        corners[c] = len(verts)
                        verts.append(points[a - 1 - base_v])
                        uvs.append(coords[b - 1 - base_t])
                    tri.append(corners[c])
                tris.append(tuple(tri))
    return bones, joints


# How far over the ground a pedestrian's root is, in units (14 cm). The game looks for the ground from the root down
# (CastRayDownThruFaces, finteray.c), and once more from this much higher up. A root that is on the ground itself misses
# it now and then, and the pedestrian falls over for no reason. As high as half a body is thick, so that who gets up
# starts from on the ground and not from in it.
ROOT_HEIGHT = 0.02


def bone_mesh(name, bone):
    """The model of one bone in game units, with the joint at the origin (for the root: ROOT_HEIGHT over the ground)."""
    bones, joints = read(name)
    verts, uvs, tris = bones[bone]
    at = joints[bone]
    if bone == NAMES[0]:
        at = (at[0], at[1] + ROOT_HEIGHT / METRE, at[2])
    mesh = brfile.Mesh()
    mesh.triangles([tuple((p[i] - at[i]) * METRE for i in range(3)) for p in verts], tris, name + "1.MAT", uvs=uvs)
    return mesh


def height(name):
    """Units from the sole to the crown."""
    return max(p[1] for verts, _, _ in read(name)[0].values() for p in verts) * METRE


def write_person(t, name):
    """PEDS/PEEPS/<name>: the bones' models, the material, the picture, and the personality (ReadPersonality).

    BuildPedestrian puts the picture <name>B on the material <name>1.MAT."""
    _, joints = read(name)
    d = "PEDS/PEEPS/" + name
    t.binary("%s/%s.DAT" % (d, name), brfile.file_info(brfile.FILE_TYPE_MODEL)
             + b"".join(bone_mesh(name, b).chunks(name[:5] + b) for b in NAMES))
    # Two-sided, or one looks through a skirt from below.
    t.binary("%s/%s.MAT" % (d, name), brfile.material_file([dict(
        name=name + "1.MAT", colour_map=name + "B", ka=0.66, kd=0.45,
        flags=brfile.BR_MATF_LIGHT | brfile.BR_MATF_SMOOTH | brfile.BR_MATF_TWO_SIDED)]))
    write_texture(t, d, name + "B", os.path.join(ASSETS, name.lower(), "skin.png"))
    lines = [FORM, MOVES, "START OF BONES"]
    for bone, parent, _ in BONES:
        lines += [bone, name[:5] + bone]
        if parent >= 0:
            offset = [(joints[bone][i] - joints[NAMES[parent]][i]) * METRE for i in range(3)]
            if parent == 0:
                offset[1] -= ROOT_HEIGHT
            lines += [v("0,0,0", "joint in this bone"), v("%.5f,%.5f,%.5f" % tuple(offset), "joint in parent")]
    tall = height(name)
    t.text("%s/%s.TXT" % (d, name), lines + [
        "END OF BONES", "START OF MOVES", "END OF MOVES",
        v("-0.03,%.3f,-0.02" % -ROOT_HEIGHT, "bounding box min"),
        v("0.03,%.3f,0.02" % (tall - ROOT_HEIGHT), "bounding box max"),
        v("0,%.3f,0" % (tall * 0.58 - ROOT_HEIGHT), "centre of mass"),
        v(VOICES + ".TXT", "sound file"),
        "JUMPHEIGHT", v(0.05, "jump height"),
    ])


def write_form(t):
    """The form file (SetUpCharacterForm, pedestrn.c) and the moves.

    - FORMS/PEOPLE.TXT: render/physics pool sizes, no axis remap, the bones (mass, box collision, ball-and-socket joint
      with no limits to the parent), the core moves (id, frame rate, looping flags, direction, animation file, flags),
      then the humanoid line, the head bone, and where a pedestrian faces who gets up: the root's axis when it lay on
      its front (1: the way the head points) and on its back (-1: away from it).
    - MOVES/*.MOV: one animation per move.
    - MOVES/PEOPLE.TXT: per-move scale and grounding."""
    form = [
        v(4, "max simple physicing at once"),
        v(2, "max boned physicing at once"),
        v(16, "max rendering at once"),
        v(4, "max stored dismembered characters"),
        "NONE",
        "START OF BONES",
    ]
    for i, (name, parent, mass) in enumerate(BONES):
        if i:
            form.append("NEXT BONE")
        form += [name, v(mass, "mass (kg)"), "BOX"]
        form += ["NONE"] if parent < 0 else ["BALLNSOCKET", v(parent, "parent bone"), v(0, "number of limits")]
    form += ["END OF BONES", "START OF MOVES"]
    moves = ["START OF MOVES"]
    for move, (_, _, rate, _) in MOVE_LIST.items():
        form += [v(move, "move id"), v(rate, "frame rate"), v("NONE", "looping reset flags"),
                 v("0,0,0", "direction of movement"), "M%03d.MOV" % move, v(0, "flags")]
        t.binary("PEDS/MOVES/M%03d.MOV" % move, move_file(move))
        moves += [v(move, "move id"), v(1.0, "scale"), "GROUND", v(ROOT_HEIGHT, "grounding offset")]
    form += ["END OF MOVES", v("HUMANOID", "not NONHUMANOID"), v(HEAD_BONE, "head bone"),
             v(1, "faces along this axis after lying on its front"), v(-1, "after lying on its back")]
    t.text("PEDS/FORMS/%s.TXT" % FORM, form)
    t.text("PEDS/MOVES/%s.TXT" % MOVES, moves + ["END OF MOVES"])


# --- giblets ------------------------------------------------------------------

# Lumps that fly off somebody who is hit: (model, size in units, how long, colour).
LUMPS = (("GIBLET", 0.016, 1.0, 0x8E1A16), ("GIBMEAT", 0.022, 1.7, 0xA8342A), ("GIBBONE", 0.012, 3.2, 0xE4D8BE))
# (least force, force per lump, most lumps, models): the harder the hit, the more and the bigger.
LUMP_SIZES = ((0.02, 0.05, 7, ("GIBLET",)), (0.2, 0.15, 5, ("GIBMEAT", "GIBBONE")))


def lump_mesh(name, size, long):
    """An uneven lump: an octahedron with its corners pulled about."""
    pull = [1.0, 0.7, 0.85, 1.1, 0.75, 0.95]
    corners = [(long, 0, 0), (-long, 0.2, 0.1), (0.1, 1, 0), (0, -1, 0.25), (0.2, 0.1, 1), (-0.1, 0, -1)]
    mesh = brfile.Mesh()
    mesh.convex([tuple(size * k * q for q in c) for c, k in zip(corners, pull)],
                [(0, 2, 4), (4, 2, 1), (1, 2, 5), (5, 2, 0), (0, 4, 3), (4, 1, 3), (1, 5, 3), (5, 0, 3)], name)
    return mesh


def lump_size_lines():
    """The giblet sizes of PEDS/SETTINGS.TXT (ReadPedGiblets)."""
    colours = {name: colour for name, _, _, colour in LUMPS}
    lines = [v(len(LUMP_SIZES), "number of giblet sizes")]
    for least, step, most, models in LUMP_SIZES:
        lines += [v(0, "flags"), v(least, "min force"), v(step, "force per instance"), v(most, "max instances"), v(len(models), "number of models")]
        for m in models:
            c = colours[m]
            lines += [v(1.0, "scale"), v(2, "palette index"), v("%d,%d,%d" % (c >> 16, c >> 8 & 255, c & 255), "colour"), m]
    return lines
