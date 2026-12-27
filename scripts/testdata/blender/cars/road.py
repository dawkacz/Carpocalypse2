"""The two-door road vehicles: one bodywork, shaped by numbers.

The coupe, the hatchback, the pickup and the off-roader are all a nose, two
doors, a cab and something behind it. ``Road`` builds that; a vehicle module
gives it the lines (waist, width, roof), the stations along the car, the
kind of tail, and draws what is its own (lamps, grille, rack, spare).

Tails: "boot" (a sloping rear window and a lid), "hatch" (an upright gate
with the window in it), "bed" (a pickup's open box behind a closed cab) and
"flat" (a wooden deck with drop sides).
"""
import numpy as np

import parts
from kit import Region, curve, line, mirrored
from parts import arch_cut


class Road:
    """One design. All lengths in metres, z to the rear (the nose at -z)."""

    lean = 0.45             # how far the side windows lean in
    bow = 0.075             # how far the windscreen bows forward
    sill_split = 0.045
    bumper_paint = "trim"
    bumper_rim = 0.0        # how much further out than the nose the bumper sits
    rim = 0.20              # wheel rim radius
    wheel_design = None
    head_lamps = ()         # (x, y, half width, half height) of each, right side
    gate_foot = 0.55        # "hatch": the gate's lower edge
    bed_floor = 0.66        # "bed": the floor behind the cab
    bed_x = 0.90            # "bed": half width inside
    cab_end = None          # "bed"/"flat": the cab's back wall
    roof_end = 1.0
    deck = 1.5              # "boot": the foot of the rear window
    spare = None
    cabin_floor = 0.36

    def __init__(self, **kw):
        self.__dict__.update(kw)
        self.width_ = curve(*self.width_points)
        self.waist_ = curve(*self.waist_points)
        self.roof_ = curve(*self.roof_points)
        bulge = curve((0.0, -0.030), (0.10, 0.004), (0.35, 0.026), (0.60, 0.034), (0.62, 0.030), (0.94, 0.018), (1.0, 0.0))
        self.bulge_ = bulge

    # -- surfaces -------------------------------------------------------------------------
    def side(self, z, y):
        z, y = np.asarray(z, float), np.asarray(y, float)
        w, h = self.width_(z), self.waist_(z)
        return np.where(y <= h + 1e-6, w + self.bulge_((y - self.SILL) / (h - self.SILL)), w - 0.012 - self.lean * (y - h))

    def rail(self, z):
        return self.side(z, self.roof_(z))

    def deck_top(self, x, z):
        e = np.clip(1 - (self.width_(z) - np.abs(x)) / 0.05, 0, 1)
        crown = curve((self.NOSE - 0.1, 0.0), (self.NOSE + 0.2, 0.022), (self.COWL, 0.030))(z)
        return self.waist_(z) + 0.018 * (1 - e * e) + crown * (1 - np.clip(np.abs(x) / 0.80, 0, 1) ** 2.5)

    def nose(self, x, y):
        back = self.rake_(y)
        e = self.side(np.full_like(np.asarray(y, float), self.NOSE), y)
        return self.NOSE - back * (1 - np.clip(np.abs(x) / e, 0, 1) ** 4)

    def yb(self):
        """Height above which a hatch leans forward."""
        return float(self.waist_(self.TAIL))

    def tail(self, x, y):
        y = np.asarray(y, float)
        yb = self.yb()
        if self.style == "hatch":
            k = (self.TAIL - self.roof_end) / max(float(self.roof_(self.roof_end)) - yb, 0.1)
            z = self.TAIL - np.maximum(y - yb, 0) * k
        else:
            z = np.full_like(y, self.TAIL)
        e = self.tail_edge(y)
        return z + 0.05 * (1 - np.clip(np.abs(x) / e, 0, 1) ** 4)

    def tail_edge(self, y):
        """Half width of the rear face at height y."""
        y = np.asarray(y, float)
        yb = self.yb()
        w = float(self.width_(self.TAIL))
        return np.where(y > yb, w - 0.012 - self.lean * (y - yb), self.side(np.full_like(y, self.TAIL), np.minimum(y, yb)))

    def top(self, x, z):
        e = np.clip(1 - (self.rail(z) - np.abs(x)) / 0.06, 0, 1)
        start = self.HEAD - self.bow * (1 - np.clip(np.abs(x) / 0.72, 0, 1) ** 2)
        end = self.roof_end if self.cab_end is None else self.cab_end
        ends = np.clip(np.minimum(z - start, end + 0.05 - z) / 0.22, 0, 1)
        return self.roof_(z) + (0.022 * (1 - e * e) + 0.030 * (1 - np.clip(np.abs(x) / 0.66, 0, 1) ** 2)) * (1 - (1 - ends) ** 2)

    def screen(self, x, z):
        e = np.clip(np.abs(x) / 0.72, 0, 1)
        return np.interp(z + self.bow * (1 - e * e), (self.COWL, self.HEAD), (float(self.waist_(self.COWL)), float(self.roof_(self.HEAD))))

    def rear_window(self, x, z):
        e = np.clip(np.abs(x) / 0.72, 0, 1)
        return np.interp(z - 0.05 * (1 - e * e), (self.roof_end, self.deck), (float(self.roof_(self.roof_end)), float(self.waist_(self.deck))))

    # -- numbers --------------------------------------------------------------------------
    def v(self, f, *a):
        return float(f(*[np.array([q], float) for q in a])[0])

    def w(self, z):
        return self.v(self.waist_, z)

    def h(self, z):
        return self.v(self.roof_, z)

    # -- photographs ----------------------------------------------------------------------
    def regions(self):
        b = ("body", "bumpers")
        z0, z1 = self.NOSE - 0.14, self.TAIL + 0.16
        x1 = max(q for _, q in self.width_points) + 0.05
        top = self.roof_max + 0.08
        r = {"L": Region("L", z0, z1, 0.18, top, b, gain=1.28, dust=self.dust),
             "T": Region("T", 0.0, x1, z0, z1, b, half=True, scale=0.85, gain=1.0, turn=True),
             "F": Region("F", -x1, x1, 0.18, self.w(self.NOSE) + 0.12, b, gain=1.30, dust=self.dust * 0.7),
             "B": Region("B", -x1, x1, 0.18, top, b, gain=1.30, dust=self.dust * 1.1),
             "I": Region("T", 0.0, x1 - 0.1, self.COWL - 0.05, self.cabin_back + 0.1, ("interior",), half=True, scale=0.42, gain=1.1, turn=True),
             "S": Region("F", -x1 + 0.1, x1 - 0.1, self.cabin_floor - 0.08, self.roof_max - 0.1, ("interior",), scale=0.45, gain=1.1),
             **parts.wheel_regions(self.R, self.TYRE, 1.1)}
        if self.style in ("bed", "flat"):
            r["C"] = Region("B", -x1, x1, self.bed_floor - 0.05, top, ("cab",), scale=0.5, gain=1.2)
        return r

    # -- building -------------------------------------------------------------------------
    def build(self, car):
        self.sides(car)
        self.top_parts(car)
        self.front(car)
        if self.style == "boot":
            self.boot(car)
        elif self.style == "hatch":
            self.hatch(car)
        else:
            self.open_back(car)
        self.bumpers(car)
        R, ARCH, S = self.R, self.ARCH, self.SILL
        parts.arches(car, "body", self.side, self.FRONT, R, ARCH, y0=S)
        parts.arches(car, "body", self.side, self.REAR, R, ARCH, y0=S)
        xf = max(q for _, q in self.width_points) - 0.06
        parts.floor(car, "body", S + 0.03, xf - 0.05, [self.NOSE + 0.02, self.FRONT - ARCH, self.FRONT + ARCH,
                                                          self.REAR - ARCH, self.REAR + ARCH, self.TAIL - 0.02])
        end = self.cab_end if self.cab_end is not None else self.roof_end
        parts.headliner(car, "body", self.roof_, self.rail, self.HEAD, end)
        self.interior(car)
        self.mirrors(car)
        if self.extras:
            self.extras(self, car)
        for s in (-1, 1):
            for x, y, rx, ry in self.head_lamps:
                z = self.v(self.nose, x, y) - 0.034
                parts.headlamp(car, "body", s * x, y, rx, z, ry, self.lamp_corners)
        if car.high:
            self.common_details(car)
            if self.details:
                self.details(self, car)
        design = self.wheel_design
        if car.quality != "lod":
            for s in (-1, 1):
                for z in (self.FRONT, self.REAR):
                    parts.wheel(car, (s * self.TRACK, R, z), R, self.TYRE, self.rim, design, "wheel_%d%s" % (z > 0, "LR"[s > 0]))
        self.flaps(car)
        parts.photo_wheel(car, R, self.TYRE, self.rim, design)

    lamp_corners = 4
    extras = None
    details = None
    dust = 0.7

    def glass(self):
        """The side windows: the door's and the quarter's."""
        D0, D1, HEAD = self.DOOR0, self.DOOR1, self.HEAD
        w, h = self.w, self.h
        rz = D0 + 0.17
        door = [(rz, w(rz) + 0.03, 0.02), (HEAD + 0.19, h(HEAD + 0.19) - 0.07, 0.03), (D1 - 0.06, h(D1 - 0.06) - 0.07, 0.03), (D1 - 0.06, w(D1) + 0.03, 0.03)]
        a = D1 + 0.06
        if self.style in ("bed", "flat"):
            b = self.cab_end - 0.06
            quarter = [(a, w(a) + 0.03, 0.02), (a, h(a) - 0.075, 0.02), (b, h(b) - 0.075, 0.02), (b, w(b) + 0.03, 0.02)] if b - a > 0.10 else None
        elif self.style == "boot":
            quarter = [(a, w(a) + 0.03, 0.02), (a, h(a) - 0.075, 0.03), (self.roof_end - 0.02, h(self.roof_end) - 0.075, 0.03),
                       (self.roof_end + 0.28, w(self.roof_end + 0.28) + 0.03, 0.02)]
        else:
            b = self.roof_end - 0.12
            quarter = [(a, w(a) + 0.03, 0.04), (a, h(a) - 0.07, 0.04), (b, h(b) - 0.07, 0.05), (self.TAIL - 0.24, w(self.TAIL - 0.24) + 0.03, 0.04)]
        return door, quarter

    def sides(self, car):
        SILL, D0, D1, NOSE, TAIL = self.SILL, self.DOOR0, self.DOOR1, self.NOSE, self.TAIL
        w, h, side = self.w, self.h, self.side
        cut = dict(gap=0.0042)
        waistline = [(z, w(z)) for z in np.linspace(NOSE, TAIL, 60)]
        front_arch = arch_cut(self.FRONT, self.R, self.ARCH, SILL)
        rear_arch = arch_cut(self.REAR, self.R, self.ARCH, SILL)
        sill = SILL + self.sill_split
        car.side("body", [(NOSE, SILL), car.follow(self.waist_, NOSE, self.COWL, swap=True), (D0, w(D0)), (D0, SILL), front_arch], side, "body", gap=0)
        car.side("body", [(self.COWL, w(self.COWL)), car.follow(self.roof_, self.HEAD, D1, swap=True), (D1, h(D1) - 0.03), (self.HEAD + 0.13, h(self.HEAD + 0.13) - 0.03),
                          (D0 + 0.03, w(D0) + 0.03), (D0, w(D0))], side, "body", gap=0)
        door_glass, quarter = self.glass()
        for s in "lr":
            view = s.upper()
            car.panel("door" + s, view, [(D0, sill), (D0, w(D0)), (D0 + 0.03, w(D0) + 0.03), (self.HEAD + 0.13, h(self.HEAD + 0.13) - 0.03, 0.03),
                                         (D1, h(D1) - 0.03), (D1, sill)], side, "body", holes=[door_glass], features=[waistline], **cut)
            car.panel("door" + s, view, door_glass, side, "glass", off=-0.012, material="WINDOW", layer="glass", gap=0, depth=0)
            if quarter:
                car.panel("win" + s, view, quarter, side, "glass", off=-0.012, material="WINDOW", layer="glass", gap=0, depth=0)
        car.side("body", [(D0, SILL), (D0, sill), (D1, sill), (D1, SILL)], side, "body", gap=0)
        holes = [quarter] if quarter else []
        start = [(D1, SILL), (D1, w(D1)), (D1, h(D1) - 0.03)]
        if self.style == "boot":
            outline = start + [car.follow(self.roof_, D1, self.roof_end, swap=True), (self.deck, w(self.deck)),
                               car.follow(self.waist_, self.deck, TAIL, swap=True), (TAIL, SILL), rear_arch]
        elif self.style == "hatch":
            yt = h(self.roof_end)
            yb = self.yb()
            outline = start + [car.follow(self.roof_, D1, self.roof_end, swap=True), (self.v(self.tail, 2.0, yt - 0.02) - 0.001, yt - 0.02),
                               (TAIL, yb), (TAIL, 0.42), (TAIL, SILL), rear_arch]
        else:
            end = self.cab_end
            outline = start + [car.follow(self.roof_, D1, end, swap=True), (end, w(end)), (end, SILL)]
        car.side("body", outline, side, "body", holes=holes, features=[waistline], gap=0)
        if self.style == "bed":
            end = self.cab_end
            car.side("body", [(end, SILL), car.follow(self.waist_, end, TAIL, swap=True), (TAIL, SILL), rear_arch], side, "body", gap=0)
        for g in [door_glass] + holes:
            car.ring("LR", g, side, 0.009, "rubber", -0.002)

    def top_parts(self, car):
        w, h = self.w, self.h
        cut = dict(gap=0.0042)
        NOSE, COWL, HEAD = self.NOSE, self.COWL, self.HEAD
        top_y = w(NOSE)
        front = lambda x: self.nose(x, np.full_like(np.asarray(x, float), top_y))
        xm = float(self.width_(COWL)) - 0.11
        xs = [0.0, 0.57 * xm, xm] if not car.high else np.linspace(0, xm, 36)
        lip = line(*[(x, self.v(front, x)) for x in xs])
        back = lambda x: COWL - self.bow * (1 - min(1, x / 0.72) ** 2)
        foot = line(*[(x, back(x) - 0.03) for x in xs])
        car.panel("bonnet", "T", mirrored([lip, *[(x, z) for x, z in reversed(foot[1])]]), self.deck_top, "body", **cut)
        for s in (-1, 1):
            o = [(s * xm, self.v(front, xm)), (s * self.v(self.width_, NOSE), NOSE),
                 line(*[(s * x, z) for x, z in car.follow(self.width_, NOSE, COWL)[1]]), (s * xm, back(xm) - 0.03)]
            car.panel("body", "T", o, self.deck_top, "body", gap=0)
        car.panel("body", "T", mirrored([foot, (self.v(self.width_, COWL), COWL), *[(x, z) for x, z in reversed([(x, back(x)) for x in xs])]]),
                  lambda x, z: self.deck_top(x, z) - 0.012, "trim", gap=0)
        ra = self.v(self.rail, HEAD)
        g = lambda z: ra + (HEAD - z) / (HEAD - COWL) * (self.v(self.width_, COWL) - ra)
        bow = lambda x, z: z - self.bow * (1 - min(1, x / 0.72) ** 2)
        hx = [x for x in xs if x < ra - 0.06]
        outer = mirrored([line(*[(x, bow(x, COWL)) for x in xs]), (g(COWL), COWL), (g(HEAD), HEAD), line(*[(x, bow(x, HEAD)) for x in reversed(hx)])])
        px = [x for x in xs if x < g(COWL) - 0.12]
        qx = [x for x in xs if x < g(HEAD) - 0.12]
        pane = mirrored([line(*[(x, bow(x, COWL + 0.035)) for x in px]), (g(COWL) - 0.075, COWL + 0.035, 0.03), (g(HEAD) - 0.055, HEAD - 0.045, 0.05),
                         line(*[(x, bow(x, HEAD - 0.045)) for x in reversed(qx)])])
        car.panel("body", "T", outer, self.screen, "body", holes=[pane], gap=0)
        car.panel("winf", "T", pane, self.screen, "glass", off=-0.008, material="WINDOW", layer="glass", gap=0, depth=0)
        car.ring("T", pane, self.screen, 0.011, "rubber")
        # roof
        end = self.cab_end if self.cab_end is not None else self.roof_end
        ridge = lambda x: HEAD - self.bow * (1 - min(1, x / 0.72) ** 2)
        if self.style == "hatch":
            rear = lambda x: self.v(self.tail, x, h(end))
        else:
            rear = lambda x: end + (0.05 * (1 - min(1, x / 0.72) ** 2) if self.style == "boot" else 0.0)
        rx = [x for x in xs if x < ra - 0.06]
        car.panel("body", "T", mirrored([line(*[(x, ridge(x)) for x in rx]), car.follow(self.rail, HEAD, end), line(*[(x, rear(x)) for x in reversed(rx)])]),
                  self.top, "body", gap=0)

    def front(self, car):
        w = self.w
        NOSE, SILL = self.NOSE, self.SILL
        top_y = w(NOSE)
        edge = lambda y: self.v(self.side, NOSE, y)
        ys = [SILL + 0.19, SILL + 0.37]
        ys = [y for y in ys if y < top_y - 0.07]
        car.panel("body", "F", mirrored([(0, SILL + 0.02), (edge(SILL + 0.02), SILL + 0.02), *[(edge(y), y) for y in ys], (edge(top_y), top_y), (0, top_y)]),
                  self.nose, "body", gap=0)

    def lamps_at_the_back(self, car, lamp, holes_in, paints):
        """The rear lamps: polygons of their own in the game, lenses in the
        photograph. ``lamp`` is the right-hand one's (x0, x1, y0, y1)."""
        car.tail_box = lamp
        x0, x1, y0, y1 = lamp
        for s in (-1, 1):
            glow = [(s * x0, y0, 0.012), (s * x1, y0, 0.012), (s * x1, y1, 0.012), (s * x0, y1, 0.012)]
            holes_in[s] = [] if car.quality == "lod" else [glow]
            if car.quality == "low":
                car.panel("body", "B", glow, self.tail, "tailred", material="TAIL", gap=0)
            elif car.high:
                car.panel(None, "B", glow, lambda x, y: self.tail(x, y) - 0.02, "trim", gap=0)
                n = len(paints)
                step = (y1 - y0 - 0.014) / n
                for k, paint in enumerate(paints):
                    a, b = y0 + 0.007 + k * step, y0 + 0.007 + (k + 1) * step - 0.006
                    car.panel(None, "B", [(s * (x0 + 0.007), a, 0.006), (s * (x1 - 0.007), a, 0.006), (s * (x1 - 0.007), b, 0.006), (s * (x0 + 0.007), b, 0.006)],
                              self.tail, paint, gap=0, off=0.010, depth=0.02)

    LAMPS = ("tailred", "backwhite", "amberlens", "brakered")

    def boot(self, car):
        w, h = self.w, self.h
        E, D, TAIL, SILL = self.roof_end, self.deck, self.TAIL, self.SILL
        wt = w(TAIL)
        xm = float(self.width_(D)) - 0.11
        xs = [0.0, 0.57 * xm, xm] if not car.high else np.linspace(0, xm, 36)
        ra = self.v(self.rail, E)
        rx = [x for x in xs if x < ra - 0.06]
        rear = lambda x: E + 0.05 * (1 - min(1, x / 0.72) ** 2)
        foot = lambda x: D + 0.05 * (1 - min(1, x / 0.72) ** 2)
        g = lambda z: ra + (z - E) / (D - E) * (float(self.width_(D)) - ra)
        outer = mirrored([line(*[(x, rear(x)) for x in rx]), (g(E), E), (g(D), D), line(*[(x, foot(x)) for x in reversed(xs)])])
        px = [x for x in xs if x < g(E) - 0.13]
        qx = [x for x in xs if x < g(D) - 0.16]
        pane = mirrored([line(*[(x, rear(x) + 0.06) for x in px]), (g(E) - 0.07, E + 0.06, 0.05), (g(D) - 0.11, D - 0.05, 0.05),
                         line(*[(x, foot(x) - 0.05) for x in reversed(qx)])])
        car.panel("body", "T", outer, self.rear_window, "body", holes=[pane], gap=0)
        car.panel("winb", "T", pane, self.rear_window, "glass", off=-0.008, material="WINDOW", layer="glass", gap=0, depth=0)
        car.ring("T", pane, self.rear_window, 0.011, "rubber")
        back = lambda x: self.v(self.tail, x, wt)
        lid = mirrored([line(*[(x, foot(x) + 0.012) for x in xs]), line(*[(x, back(x) - 0.02) for x in reversed(xs)])])
        car.panel("trunk", "T", lid, self.deck_top, "body", gap=0.0042)
        for s in (-1, 1):
            o = [(s * xm, D), (s * self.v(self.width_, D), D), line(*[(s * x, z) for x, z in car.follow(self.width_, D, TAIL)[1]]),
                 (s * xm, back(xm) - 0.02)]
            car.panel("body", "T", o, self.deck_top, "body", gap=0)
        # the lip behind the lid
        car.panel("body", "T", mirrored([line(*[(x, back(x) - 0.02) for x in xs]), (self.v(self.width_, TAIL), TAIL), line(*[(x, back(x)) for x in reversed(xs)])]),
                  self.deck_top, "body", gap=0)
        lamp = self.tail_lamp
        holes = {}
        self.lamps_at_the_back(car, lamp, holes, self.LAMPS)
        e = lambda y: self.v(self.tail_edge, y)
        for s in (-1, 1):
            o = [(0, SILL + 0.04), (s * e(SILL + 0.04), SILL + 0.04), (s * e(0.42), 0.42), (s * e((0.42 + wt) / 2), (0.42 + wt) / 2), (s * e(wt), wt), (0, wt)]
            car.panel("body", "B", o, self.tail, "body", holes=holes[s], gap=0)

    def hatch(self, car):
        w, h = self.w, self.h
        SILL, TAIL, E = self.SILL, self.TAIL, self.roof_end
        cut = dict(gap=0.0042)
        yb = self.yb()
        gate_top, gate_foot = h(E) - 0.03, self.gate_foot
        e = lambda y: self.v(self.tail_edge, y)
        x_gate = self.tail_lamp[0] - 0.025
        gate = mirrored([(0, gate_foot), (x_gate, gate_foot, 0.03), (x_gate, yb), (e(gate_top) - 0.05, gate_top, 0.03), (0, gate_top)])
        light = mirrored([(0, yb + 0.035), (e(yb + 0.035) - 0.115, yb + 0.035, 0.04), (e(gate_top - 0.06) - 0.095, gate_top - 0.06, 0.05), (0, gate_top - 0.06)])
        xf = 0.9 * x_gate
        car.panel("trunk", "B", gate, self.tail, "body", holes=[light], features=[[(-xf, yb), (xf, yb)]], **cut)
        car.panel("winb", "B", light, self.tail, "glass", off=-0.006, material="WINDOW", layer="glass", gap=0, depth=0)
        car.ring("B", light, self.tail, 0.010, "rubber")
        holes = {}
        self.lamps_at_the_back(car, self.tail_lamp, holes, self.LAMPS)
        for s in (-1, 1):
            o = [(s * x_gate, 0.42), (s * e(0.42), 0.42), (s * e((0.42 + yb) / 2), (0.42 + yb) / 2), (s * e(yb), yb), (s * e(h(E)), h(E)),
                 (s * (e(gate_top) - 0.05), gate_top), (s * x_gate, yb), (s * x_gate, gate_foot)]
            car.panel("body", "B", o, self.tail, "body", holes=holes[s], gap=0)
        car.panel("body", "B", mirrored([(0, gate_top), (e(gate_top) - 0.05, gate_top), (e(h(E)), h(E)), (0, h(E))]), self.tail, "body", gap=0)
        car.panel("body", "B", mirrored([(0, SILL + 0.04), (e(SILL + 0.04), SILL + 0.04), (e(0.42), 0.42), (x_gate, 0.42), (x_gate, gate_foot), (0, gate_foot)]),
                  self.tail, "body", gap=0)
        self.gate = (gate_top, gate_foot)

    def open_back(self, car):
        """The cab's back wall, and the bed or the deck behind it."""
        w, h = self.w, self.h
        C, TAIL, SILL, F = self.cab_end, self.TAIL, self.SILL, self.bed_floor
        e = lambda z, y: self.v(self.side, z, y)
        yr = h(C)
        wall = lambda x, y: np.full_like(np.asarray(y, float), C + 0.001)
        pane = mirrored([(0, w(C) + 0.07), (e(C, w(C)) - 0.22, w(C) + 0.07, 0.04), (e(C, yr - 0.1) - 0.17, yr - 0.10, 0.05), (0, yr - 0.10)])
        back = mirrored([(0, SILL + 0.05), (e(C, F) - 0.02, SILL + 0.05), (e(C, w(C)), w(C)), (e(C, yr), yr), (0, yr)])
        car.panel("body", "B", back, wall, "body", holes=[pane], gap=0, region="C", layer="cab")
        car.panel("winb", "B", pane, wall, "glass", off=-0.006, material="WINDOW", layer="glass", gap=0, depth=0)
        car.ring("B", pane, wall, 0.010, "rubber", layer="cab")
        lamp = self.tail_lamp
        holes = {}
        x1 = float(self.width_(TAIL))
        flat = self.style == "flat"
        top = F if flat else w(TAIL)
        gx = lamp[0] - 0.02
        self.lamps_at_the_back(car, lamp, holes, self.LAMPS)
        for s in (-1, 1):
            foot = lamp[2] - 0.05
            o = [(s * gx, foot), (s * e(TAIL, foot), foot), (s * e(TAIL, top), top), (s * gx, top)]
            car.panel("body", "B", o, self.tail, "body", holes=holes[s], gap=0)
        low = lamp[2] - 0.05
        car.panel("body", "B", mirrored([(0, SILL + 0.04), (e(TAIL, SILL + 0.04), SILL + 0.04), (e(TAIL, low), low), (gx, low), (0, low)]),
                  self.tail, "body", gap=0)
        how = dict(layer="body", uv="swatch")
        bx = self.bed_x
        if flat:
            self.flat_deck(car, gx)
            return
        # the tailgate, and the wall behind it where it closes
        gate = mirrored([(0, F), (gx - 0.004, F, 0.02), (gx - 0.004, top, 0.02), (0, top)])
        car.panel("trunk", "B", gate, self.tail, "body", gap=0.0042)
        car.panel("body", "B", mirrored([(0, low), (gx, low), (gx, F), (0, F)]), self.tail, "body", gap=0)
        car.faces("trunk", [(-gx + 0.02, F + 0.01, TAIL - 0.035), (gx - 0.02, F + 0.01, TAIL - 0.035), (gx - 0.02, top, TAIL - 0.035),
                            (-gx + 0.02, top, TAIL - 0.035)], [(0, 1, 2, 3)], "liner")
        # floor, inner walls, rail caps
        car.panel("body", "T", mirrored([(0, C), (bx, C), (bx, TAIL - 0.04), (0, TAIL - 0.04)]), lambda x, z: np.full_like(np.asarray(z, float), F),
                  "liner", gap=0)
        ya = w(C)
        for s in (-1, 1):
            q = [(s * bx, F, C), (s * bx, F, TAIL - 0.02), (s * bx, top, TAIL - 0.02), (s * bx, ya, C)]
            car.faces("body", q, [(0, 1, 2, 3)] if s < 0 else [(3, 2, 1, 0)], "liner", **{"layer": "body"})
            xo = e(TAIL, top)
            z0, z1 = C + 0.01, TAIL
            car.box("body", (min(s * bx, s * xo), top - 0.03, z0), (max(s * bx, s * xo), top + 0.015, z1), "trim", 0.012, layer="body", skip="U")
        car.faces("body", [(-bx, F, C + 0.02), (bx, F, C + 0.02), (bx, ya, C + 0.02), (-bx, ya, C + 0.02)], [(0, 3, 2, 1)], "liner")

    def flat_deck(self, car, gx):
        C, TAIL, F = self.cab_end, self.TAIL, self.bed_floor
        x1 = float(self.width_(TAIL)) + 0.02
        how = dict(layer="body", uv="photo", regions={"T": "T", "L": "L", "R": "L", "F": "F", "B": "B"})
        # boards, seen from above
        car.panel("body", "T", mirrored([(0, C + 0.04), (x1, C + 0.04), (x1, TAIL - 0.02), (0, TAIL - 0.02)]),
                  lambda x, z: np.full_like(np.asarray(z, float), F), "wood", gap=0)
        car.faces("body", [(-x1, F - 0.02, C + 0.04), (x1, F - 0.02, C + 0.04), (x1, F - 0.02, TAIL - 0.02), (-x1, F - 0.02, TAIL - 0.02)], [(0, 1, 2, 3)], "dark")
        for s in (-1, 1):
            car.box("body", (s * x1 - 0.035, F - 0.07, C + 0.04), (s * x1 + 0.035, F + 0.01, TAIL - 0.02), "trim", 0.012, layer="body")
            for y in (F + 0.04, F + 0.17):
                car.box("body", (s * x1 - 0.022, y, C + 0.10), (s * x1 + 0.022, y + 0.09, TAIL - 0.08), "wood", 0.008, **how)
            for z in (C + 0.11, (C + TAIL) / 2, TAIL - 0.09) if car.quality != "lod" else ():
                car.box("body", (s * x1 - 0.028, F, z - 0.03), (s * x1 + 0.028, F + 0.28, z + 0.03), "steel", 0.008, layer="body")
        # headboard behind the cab
        for x in np.linspace(-x1 + 0.03, x1 - 0.03, 4) if car.quality != "lod" else ():
            car.box("body", (x - 0.025, F, C + 0.05), (x + 0.025, self.w(C) + 0.28, C + 0.10), "trim", 0.01, layer="extras", skip="U")
        for y in (F + 0.30, self.w(C) + 0.22):
            car.box("body", (-x1 + 0.02, y, C + 0.06), (x1 - 0.02, y + 0.05, C + 0.09), "trim", 0.01, layer="extras")
        # the drop side at the tail is the flap
        for y in (F + 0.015, F + 0.14):
            car.box("trunk", (-x1 + 0.08, y, TAIL - 0.07), (x1 - 0.08, y + 0.11, TAIL - 0.02), "wood", 0.008, **how)
        for x in (-x1 + 0.10, 0.0, x1 - 0.10) if car.quality != "lod" else ():
            car.box("trunk", (x - 0.025, F + 0.01, TAIL - 0.035), (x + 0.025, F + 0.27, TAIL - 0.005), "steel", 0.008, layer="body", skip="U")
        # mudguards over the rear wheels
        for s in (-1, 1):
            car.box("body", (min(s * 0.70, s * (x1 - 0.02)), F - 0.08, self.REAR - self.ARCH), (max(s * 0.70, s * (x1 - 0.02)), F - 0.03, self.REAR + self.ARCH),
                    "dark", 0.012, layer="body")

    def bumpers(self, car):
        lo, hi = self.bumper_y
        mid = (lo + hi) / 2
        t = hi - lo
        section = [(-0.02, lo), (0.030, lo + 0.005), (0.044, lo + 0.27 * t), (0.044, hi - 0.24 * t), (0.028, hi - 0.03 * t), (-0.02, hi)]
        if car.quality == "lod":
            section = [section[0], section[2], section[3], section[5]]
        vn = lambda x: self.v(self.nose, x, mid)
        vt = lambda x: self.v(self.tail, x, mid)
        W = float(self.width_(self.NOSE))
        Wt = float(self.width_(self.TAIL))
        plan = lambda f, z, s, W: [(0, f(0.0) + s * 0.018), (0.5 * W, f(0.5 * W) + s * 0.018), (0.8 * W, f(0.8 * W) + s * 0.018), (0.96 * W, z - s * 0.01),
                                   (W + 0.012, z - s * 0.10), (W + 0.03, z - s * 0.30)]
        parts.bumper(car, "fbmp", plan(vn, self.NOSE - self.bumper_rim, -1, W), section, self.bumper_paint, "F")
        parts.bumper(car, "rbmp", plan(vt, self.TAIL, 1, Wt), section, self.bumper_paint, "B")

    def mirrors(self, car):
        x = float(self.width_(self.DOOR0)) + 0.11
        y = self.w(self.DOOR0)
        z = self.DOOR0 + 0.09
        for s in (-1, 1):
            car.box("body", (s * x - 0.07, y + 0.02, z - 0.04), (s * x + 0.07, y + 0.12, z + 0.04), "body", 0.03, layer="extras", tilt=-8, turn=s * -10)
            car.box("body", (s * (x - 0.11) - 0.05, y + 0.005, z - 0.025), (s * (x - 0.11) + 0.05, y + 0.045, z + 0.025), "trim", 0.012, layer="extras", detail=True)
            car.box("body", (s * x - 0.060, y + 0.032, z + 0.038), (s * x + 0.060, y + 0.108, z + 0.044), "mirror", 0.02, layer="extras", detail=True, turn=s * -10)

    def interior(self, car):
        how = dict(layer="interior", regions={"T": "I", "F": "S", "B": "S"}, uv="photo")
        if car.quality == "lod":
            return
        fy, x = self.cabin_floor, float(self.width_(0)) - 0.09
        back = self.cabin_back
        car.faces("body", [(-x, fy, self.COWL), (x, fy, self.COWL), (x, fy, back), (-x, fy, back)], [(0, 3, 2, 1)], "carpet", **how)
        dy = self.w(self.COWL) - 0.30
        car.box("body", (-x, dy, self.COWL - 0.04), (x, dy + 0.26, self.COWL + 0.30), "dash", 0.05, skip="ULRF", **how)
        sx, sz = 0.38 * x / 0.76, self.DOOR1 - 0.28
        sh = min(0.62, self.roof_max - fy - 0.35)
        for s in (-1, 1):
            parts.seat(car, "body", s * sx, sz, fy + 0.03, 0.52, back=sh, head=self.head_rests, depth=0.48)
        if self.rear_bench:
            car.box("body", (-x + 0.12, fy + 0.04, back - 0.55), (x - 0.12, fy + 0.22, back - 0.10), "seat", 0.05, skip="UB", **how)
        parts.steering_wheel(car, "body", -sx, dy + 0.22, self.COWL + 0.40)
        if car.high:
            car.box(None, (-sx - 0.20, dy + 0.22, self.COWL + 0.06), (-sx + 0.20, dy + 0.30, self.COWL + 0.28), "dash", 0.03, "interior")
            car.box(None, (-0.05, fy, self.COWL + 0.28), (0.05, fy + 0.15, sz + 0.2), "dash", 0.03, "interior")
            for q in (-sx, sx):
                for z in np.linspace(sz - 0.2, sz + 0.2, 6):
                    car.box(None, (q - 0.20, fy + 0.175, z), (q + 0.20, fy + 0.184, z + 0.012), "carpet", 0.003, "interior")

    head_rests = True
    rear_bench = False

    def flaps(self, car):
        w = self.w
        xn = float(self.width_(self.COWL)) - 0.11
        car.flap("bonnet", "x+z", (-xn, w(self.COWL), self.COWL), (xn, w(self.COWL), self.COWL), (-xn, w(self.NOSE), self.NOSE))
        xd = float(self.width_(self.DOOR0)) + 0.015
        for s, kind in ((-1, "-x"), (1, "+x")):
            car.flap("door" + "lr"[s > 0], kind, (s * xd, self.SILL, self.DOOR0), (s * xd, w(self.DOOR0), self.DOOR0), (s * xd, self.SILL, self.DOOR1))
        if self.style == "boot":
            x = float(self.width_(self.deck)) - 0.11
            car.flap("trunk", "x-z", (-x, w(self.deck), self.deck), (x, w(self.deck), self.deck), (-x, w(self.TAIL), self.TAIL))
        elif self.style == "hatch":
            top, foot = self.gate
            x = self.tail_lamp[0] - 0.05
            car.flap("trunk", "x+y", (-x, top, self.roof_end), (x, top, self.roof_end), (-x, foot, self.TAIL))
        else:
            x = self.tail_lamp[0] - 0.04
            top = self.bed_floor + 0.27 if self.style == "flat" else w(self.TAIL)
            car.flap("trunk", "x-y", (-x, self.bed_floor, self.TAIL), (x, self.bed_floor, self.TAIL), (-x, top, self.TAIL))

    def common_details(self, car):
        side, w = self.side, self.w
        D0, D1 = self.DOOR0, self.DOOR1
        both = (("L", -1), ("R", 1))
        for a, b in both:
            z = D1 - 0.16
            car.panel(None, a, [(z - 0.095, w(z) - 0.14, 0.012), (z + 0.055, w(z) - 0.14, 0.012), (z + 0.055, w(z) - 0.08, 0.012), (z - 0.095, w(z) - 0.08, 0.012)],
                      side, "dark", gap=0, off=0.0006, depth=0.001)
            x = self.v(side, z, w(z) - 0.11)
            car.box(None, (b * (x + 0.014) - 0.012, w(z) - 0.122, z - 0.085), (b * (x + 0.014) + 0.012, w(z) - 0.100, z + 0.045), "chrome", 0.008)
            for zc in (self.FRONT, self.REAR):
                t = np.radians(np.linspace(-8, 188, 60))
                car.tube(car.on(a, np.stack([zc + (self.ARCH + 0.004) * np.cos(t), self.R + (self.ARCH + 0.004) * np.sin(t)], 1), side, -0.002), 0.010, "trim")
            z = np.linspace(self.NOSE + 0.02, D0, 40)
            car.strip(a, [(q, w(q) - 0.03) for q in z], side, 0.004, 0.006, "chrome")
            z = np.linspace(D1, self.TAIL - 0.02, 40)
            if self.style not in ("flat",):
                car.strip(a, [(q, w(q) - 0.03) for q in z], side, 0.004, 0.006, "chrome")
        for s in (-1, 1):                                  # wipers
            x0, x1 = (-0.50, 0.02) if s < 0 else (0.06, 0.55)
            p = [(x0, self.COWL), (x0 + 0.1, self.COWL + 0.015), (x1, self.COWL + 0.045)]
            car.tube(car.on("T", p, self.screen, 0.014), 0.006, "trim")
        car.tube([(0.36, self.SILL + 0.05, self.TAIL - 0.3), (0.36, self.SILL + 0.045, self.TAIL + 0.07)], 0.030, "steel")
        car.lathe([(0.026, 0), (0.026, -0.05), (0, -0.05)], "dark", (0.36, self.SILL + 0.045, self.TAIL + 0.071), "z", 24)


def rect_lamp(car, design, s, x, y, rx, ry, paint="lampglass"):
    """A rectangular headlamp in the nose: a chrome surround, a bowl and glass."""
    if not car.high:
        return
    o = [(s * (x - rx), y - ry, 0.014), (s * (x + rx), y - ry, 0.014), (s * (x + rx), y + ry, 0.014), (s * (x - rx), y + ry, 0.014)]
    car.panel(None, "F", o, lambda a, b: design.nose(a, b) - 0.004, "reflector", gap=0, depth=0.01)
    car.ring("F", o, design.nose, 0.008, "chrome", 0.012)
    car.lathe([(min(rx, ry) * 0.35, 0.0), (min(rx, ry) * 0.2, -0.014), (0, -0.016)], "bulb", (s * x, y, design.v(design.nose, x, y) - 0.008), "z", 24)
    car.panel(None, "F", o, lambda a, b: design.nose(a, b) - 0.026, paint, gap=0, depth=0.002)


def grille(car, design, x, y0, y1, bars=6, bar="silver", frame="chrome", upright=0):
    """A grille in the nose: a dark opening with bars across (or up and down)."""
    o = [(-x, y0, 0.02), (x, y0, 0.02), (x, y1, 0.02), (-x, y1, 0.02)]
    car.panel(None, "F", o, lambda a, b: design.nose(a, b) - 0.004, "dark", gap=0, depth=0.01)
    car.ring("F", o, design.nose, 0.008, frame, 0.008)
    for y in np.linspace(y0 + 0.022, y1 - 0.022, bars):
        car.tube(car.on("F", [(q, y) for q in np.linspace(-x + 0.015, x - 0.015, 40)], design.nose, 0.010), 0.006, bar)
    for q in np.linspace(-x, x, upright + 2)[1:-1]:
        car.tube(car.on("F", [(q, y) for y in np.linspace(y0 + 0.01, y1 - 0.01, 12)], design.nose, 0.013), 0.008, bar)
