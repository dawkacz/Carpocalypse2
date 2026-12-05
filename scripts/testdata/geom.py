"""2D/3D geometry helpers for synthetic track and vehicle mesh builders.

Pure math and sampling: no BRender file formats. Coordinates follow the test
track convention (x right, y up, z toward the bottom of the map).
"""

import math
import random
from typing import Callable, List, Optional, Sequence, Tuple, Union

Vec2 = Tuple[float, float]
Vec3 = Tuple[float, float, float]

# Callable (x, z) -> height in model units. Flat until track.elevation.install().
HeightFn = Callable[[float, float], float]

_FLAT_HEIGHT: HeightFn = lambda x, z: 0.0
_height_fn: HeightFn = _FLAT_HEIGHT


def set_height_fn(fn: Optional[HeightFn]) -> None:
    """Install the global height sampler used by ``height_at`` and mesh builders.

    Pass ``None`` to restore the flat ``y = 0`` plane. ``track.elevation.install``
    sets the test track's hills, camber and verge ripple; mesh builders keep
    calling ``height_at``."""
    global _height_fn
    _height_fn = _FLAT_HEIGHT if fn is None else fn


def height_at(x: float, z: float) -> float:
    """Ground elevation at map coordinates ``(x, z)`` in model units."""
    return _height_fn(x, z)


def seeded_rng(seed: int) -> random.Random:
    """Deterministic RNG for procedural placement.

    Callers that need byte-identical output across Python versions must only use
    ``rnd.random()`` (same contract as ``track.layout`` scenery placement)."""
    return random.Random(seed)


def vec2_add(a: Vec2, b: Vec2) -> Vec2:
    return a[0] + b[0], a[1] + b[1]


def vec2_sub(a: Vec2, b: Vec2) -> Vec2:
    return a[0] - b[0], a[1] - b[1]


def vec2_scale(v: Vec2, s: float) -> Vec2:
    return v[0] * s, v[1] * s


def vec2_len(v: Vec2) -> float:
    return math.hypot(v[0], v[1])


def vec2_normalize(v: Vec2) -> Vec2:
    n = vec2_len(v)
    if n < 1e-12:
        return 0.0, 0.0
    return v[0] / n, v[1] / n


def vec2_dot(a: Vec2, b: Vec2) -> float:
    return a[0] * b[0] + a[1] * b[1]


def vec2_cross_z(a: Vec2, b: Vec2) -> float:
    """Signed z component of cross((a,0), (b,0))."""
    return a[0] * b[1] - a[1] * b[0]


def right_of_heading(tangent: Vec2) -> Vec2:
    """Unit vector to the right of a horizontal heading ``(tx, tz)`` (y up)."""
    tx, tz = vec2_normalize(tangent)
    return -tz, tx


def lerp(a: float, b: float, t: float) -> float:
    return a + (b - a) * t


def lerp2(a: Vec2, b: Vec2, t: float) -> Vec2:
    return lerp(a[0], b[0], t), lerp(a[1], b[1], t)


def sample_arc(
    centre: Vec2,
    radius: float,
    angle_start: float,
    sweep: float,
    spacing: float,
    turn: int = 1,
) -> List[Vec2]:
    """Points along a circular arc at roughly ``spacing`` apart.

    ``sweep`` is the angle subtended (radians, positive). ``turn`` is +1 for
    increasing angle (clockwise in x-right, z-down map space), -1 for decreasing."""
    if radius <= 0 or spacing <= 0:
        raise ValueError("radius and spacing must be positive")
    steps = max(2, int(math.ceil(abs(sweep) * radius / spacing)))
    return [
        (
            centre[0] + radius * math.cos(angle_start + turn * sweep * k / steps),
            centre[1] + radius * math.sin(angle_start + turn * sweep * k / steps),
        )
        for k in range(steps + 1)
    ]


def _resample_polyline(points: Sequence[Vec2], spacing: float) -> List[Vec2]:
    """Insert points so no segment is longer than ``spacing``."""
    if not points:
        return []
    out = [points[0]]
    for k in range(1, len(points)):
        a, b = points[k - 1], points[k]
        seg = vec2_len(vec2_sub(b, a))
        steps = max(1, int(math.ceil(seg / spacing)))
        for m in range(1, steps + 1):
            out.append(lerp2(a, b, m / steps))
    return out


def fillet_polyline(
    vertices: Sequence[Tuple[float, float, float]],
    closed: bool,
    spacing: float,
) -> List[Vec2]:
    """Dense centreline through rounded corners.

    Each vertex is ``(x, z, fillet_radius)``. A radius of zero is only allowed at
    the ends of an open polyline. Uses the same tangent-arc construction as
    ``track.layout.Road`` by delegating to it when importable.
    """
    from track.layout import Road  # local import: track package

    road = Road(vertices, closed=closed)
    points = list(road.points)
    if spacing > 0:
        if closed:
            points.append(points[0])
        points = _resample_polyline(points, spacing)
        if closed and points and points[-1] != points[0]:
            points.append(points[0])
    return points


def frames_along_polyline(points: Sequence[Vec2]) -> List[Tuple[Vec2, Vec2, Vec2]]:
    """Per-point ``(position, unit_tangent, unit_right)`` along a polyline."""
    if len(points) < 2:
        raise ValueError("need at least two points")
    frames = []
    for k in range(len(points)):
        if k == 0:
            tan = vec2_normalize(vec2_sub(points[1], points[0]))
        elif k == len(points) - 1:
            tan = vec2_normalize(vec2_sub(points[k], points[k - 1]))
        else:
            tan = vec2_normalize(vec2_sub(points[k + 1], points[k - 1]))
        frames.append((points[k], tan, right_of_heading(tan)))
    return frames


def sample_arc_road(road, spacing: Optional[float] = None) -> List[Tuple[float, float, float, float, float]]:
    """Centre-line samples from a ``track.layout.Road``.

    Returns ``(x, z, distance_along, tangent_x, tangent_z)`` tuples. With
    ``spacing``, re-walks the road at that arc-length step using ``point_at`` /
    ``tangent_at``; otherwise uses the road's built-in samples and ``road.s``.
    """
    if spacing is None:
        out = []
        for (x, z), s in zip(road.points, road.s):
            tx, tz = road.tangent_at(s)
            out.append((x, z, s, tx, tz))
        return out
    if spacing <= 0:
        raise ValueError("spacing must be positive")
    n = max(2, int(math.ceil(road.length / spacing)))
    out = []
    for k in range(n + 1):
        s = road.length * k / n if road.closed else min(road.length, road.length * k / n)
        if not road.closed and k == n:
            s = road.length
        x, z = road.point_at(s)
        tx, tz = road.tangent_at(s)
        out.append((x, z, s, tx, tz))
    return out


def offset_polyline(
    centreline: Sequence[Vec2],
    lateral: Union[float, Sequence[float]],
) -> List[Vec2]:
    """Offset a centreline to the right by ``lateral`` (scalar or per-point)."""
    frames = frames_along_polyline(centreline)
    if isinstance(lateral, (int, float)):
        amounts = [float(lateral)] * len(frames)
    else:
        amounts = list(lateral)
        if len(amounts) != len(frames):
            raise ValueError("lateral sequence length must match centreline")
    return [
        (p[0] + r[0] * d, p[1] + r[1] * d)
        for (p, _t, r), d in zip(frames, amounts)
    ]