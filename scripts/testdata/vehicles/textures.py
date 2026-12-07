"""Original paint and light pixelmaps for the synthetic test cars.

Every retail car archive carries ``.P08`` / ``.P16`` textures on the body;
the Blender bodies are UV-mapped (``build_vehicles.export_obj``) and these
maps are what those UVs sample. Nothing here is taken from retail files:
each stem gets a small procedural livery derived from its body colour and
``menu_livery`` mark.

``LoadCar`` loads every PIX under ``CARS/<name>/PIX8`` and ``PIX16`` before
the materials, so ``colour_map`` identifiers resolve with ``BrMapFind``.
"""
import math

from vehicles.specs import VEHICLES

# Power-of-two paint map. Large enough that panel lines stay sharp when the
# car fills the chase camera; small enough to keep the smoke DATA tree light.
PAINT_SIZE = 64
# Tail / head lamp frames for FUNK texturebits (#86); square and tiny.
LIGHT_SIZE = 16


def _rgb(colour):
    """0xRRGGBB -> (r, g, b)."""
    return ((colour >> 16) & 0xFF, (colour >> 8) & 0xFF, colour & 0xFF)


def _mix(a, b, t):
    return tuple(int(round(a[i] + (b[i] - a[i]) * t)) for i in range(3))


def _shade(c, k):
    """Scale RGB by ``k`` (clamped)."""
    return tuple(max(0, min(255, int(round(c[i] * k)))) for i in range(3))


def paint_map_name(spec):
    """Pixelmap identifier of ``spec``'s body paint (``BrMapFind`` / colour_map)."""
    return spec["name"] + "BODY"


def paint_pixels(spec, size=PAINT_SIZE):
    """Row-major (r, g, b) body paint for ``spec``, ``size`` square.

    UVs from the Blender export are cylindrical around Y (u around the car,
    v up the height), so horizontal bands are belt lines and vertical bands
    are pillars / door cuts. ``menu_livery`` 1 (COUPE) adds a shoulder stripe.
    """
    base = _rgb(spec["colour"])
    dark = _shade(base, 0.55)
    light = _mix(base, (255, 255, 255), 0.28)
    accent = _shade(base, 0.35) if spec.get("menu_livery", 0) else dark
    out = []
    for j in range(size):
        v = (j + 0.5) / size
        for i in range(size):
            u = (i + 0.5) / size
            # Soft metallic shade along the belt so a flat map still reads as paint.
            tone = 0.88 + 0.12 * math.sin(u * math.pi * 2.0)
            c = _shade(base, tone)
            # Panel / door seam every quarter turn (four "sides").
            frac = (u * 4.0) % 1.0
            seam = min(frac, 1.0 - frac)
            if seam < 0.035:
                c = _mix(c, dark, 1.0 - seam / 0.035)
            # Rocker / sill darker band near the bottom of the UV.
            if v < 0.18:
                c = _mix(c, dark, 0.55 * (1.0 - v / 0.18))
            # Roof highlight near the top.
            if v > 0.78:
                c = _mix(c, light, 0.4 * ((v - 0.78) / 0.22))
            # Optional shoulder livery (COUPE band).
            if spec.get("menu_livery", 0) and 0.42 <= v <= 0.55:
                c = _mix(c, accent, 0.85)
                if abs(v - 0.485) < 0.012:
                    c = _mix(c, (255, 255, 255), 0.35)
            # Fine noise so neighbouring cars of the same colour still differ.
            n = ((i * 37 + j * 91 + len(spec["name"]) * 13) % 17) / 17.0
            c = _mix(c, light if n > 0.5 else dark, 0.06 * abs(n - 0.5) * 2.0)
            out.append(c)
    return out


def light_map_name(spec, kind, on):
    """Pixelmap id for a lamp frame: ``kind`` is ``TAIL`` or ``LIGHTS``, ``on`` lit."""
    return "%s%s%s" % (spec["name"], kind, "ON" if on else "OFF")


def light_pixels(spec, kind, on, size=LIGHT_SIZE):
    """Solid-ish lamp tile for FUNK frames (off = dim, on = bright).

    ``TAIL`` is red (brake); ``LIGHTS`` is white/amber (reverse / head).
    """
    if kind == "TAIL":
        colour = (255, 48, 40) if on else (72, 16, 14)
    else:
        colour = (255, 240, 200) if on else (90, 80, 50)
    edge = _shade(colour, 0.45)
    out = []
    mid = (size - 1) / 2.0
    for j in range(size):
        for i in range(size):
            # Soft vignette so the lamp reads as a lens, not a flat tile.
            r = math.hypot(i - mid, j - mid) / max(1.0, mid)
            if r > 1.0:
                out.append(edge)
            else:
                out.append(_mix(colour, edge, r * r * 0.55))
    return out


def vehicle_paint_materials(spec):
    """``brfile.material_chunks`` kwargs for ``spec``, with BODY textured.

    Flat-colour parts (glass, tyres, hubs, lamps) stay untextured; the BODY
    material points at ``paint_map_name``. Lamp materials keep a solid colour
    so #86 can swap their maps via FUNK without changing the mesh roles.
    """
    from brfile import BR_MATF_LIGHT
    from vehicles.specs import vehicle_colours

    mats = []
    body = spec["name"] + ".MAT"
    for name, colour in vehicle_colours(spec).items():
        entry = dict(name=name, colour=colour, flags=BR_MATF_LIGHT, ka=0.7, kd=0.5)
        if name == body:
            # White modulate so the paint map carries the livery colour;
            # SmoothificateCarMaterial still lights at ka/kd.
            entry["colour"] = 0xFFFFFF
            entry["colour_map"] = paint_map_name(spec)
        mats.append(entry)
    return mats


def write_vehicle_pixelmaps(t, spec):
    """Write paint (and lamp frame) PIX under ``CARS/<name>/`` for ``spec``."""
    d = "CARS/" + spec["name"]
    t.image(d, paint_map_name(spec), PAINT_SIZE, PAINT_SIZE, rgb=paint_pixels(spec))
    for kind in ("TAIL", "LIGHTS"):
        for on in (False, True):
            t.image(d, light_map_name(spec, kind, on), LIGHT_SIZE, LIGHT_SIZE,
                    rgb=light_pixels(spec, kind, on))


def write_all_vehicle_pixelmaps(t):
    """Paint + lamp PIX for every stem in ``VEHICLES``."""
    for spec in VEHICLES:
        write_vehicle_pixelmaps(t, spec)
