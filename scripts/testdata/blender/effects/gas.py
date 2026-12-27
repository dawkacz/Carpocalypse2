"""A small gas solver and a fire-and-smoke picture maker, in numpy.

The sprites of explosions, flames, smoke and spray are pictures of simulated
gas: incompressible flow on a periodic grid (semi-Lagrangian advection, the
pressure solved with an FFT), with heat that rises and burns out into soot.
The picture is taken along one grid axis and lit along another one, so both
are running sums over the grid.

Arrays are indexed [z, x, y]: z up, x to the right of the picture, y away
from the viewer. Lengths are grid cells, times are solver steps.
"""
import numpy as np
from scipy import fft
from scipy.ndimage import gaussian_filter, map_coordinates


def noise3(shape, seed, low, high, slope=1.2):
    """Periodic 3D noise with waves of ``low``..``high`` per shortest side; mean 0, std 1."""
    n = min(shape)
    k = [np.fft.fftfreq(s) * n for s in shape[:2]] + [np.fft.rfftfreq(shape[2]) * n]
    f = np.sqrt(k[0][:, None, None] ** 2 + k[1][None, :, None] ** 2 + k[2][None, None, :] ** 2)
    amp = np.where((f >= low) & (f <= high), np.maximum(f, 1) ** -(slope + 1.0), 0)
    phase = np.random.default_rng(seed).random(f.shape)
    out = fft.irfftn(amp * np.exp(2j * np.pi * phase), s=shape, workers=-1)
    return (out / out.std()).astype(np.float32)


class Gas:
    """The state of the gas: ``vel`` [3, ...], ``heat`` (0 cold, 1 burning) and ``soot``."""

    def __init__(self, shape, seed=0):
        self.shape = shape
        self.vel = np.zeros((3,) + shape, np.float32)
        self.heat = np.zeros(shape, np.float32)
        self.soot = np.zeros(shape, np.float32)
        self.grid = np.stack(np.meshgrid(*[np.arange(n, dtype=np.float32) for n in shape], indexing="ij"))
        k = [2 * np.pi * np.fft.fftfreq(s) for s in shape[:2]] + [2 * np.pi * np.fft.rfftfreq(shape[2])]
        self.k = [k[0][:, None, None], k[1][None, :, None], k[2][None, None, :]]
        self.k2 = self.k[0] ** 2 + self.k[1] ** 2 + self.k[2] ** 2
        self.k2[0, 0, 0] = 1
        # Everything fades out near the edges, so nothing comes back in on the other side.
        edge = np.ones(shape, np.float32)
        for a, n in enumerate(shape):
            d = np.minimum(np.arange(n), n - 1 - np.arange(n)) / 6.0
            edge *= np.clip(d, 0, 1).reshape([-1 if b == a else 1 for b in range(3)])
        self.edge = edge

    def project(self, divergence=None):
        """Take out of the flow what compresses it; ``divergence`` is what may remain (expansion)."""
        v = [fft.rfftn(c, workers=-1) for c in self.vel]
        div = 1j * sum(k * c for k, c in zip(self.k, v))
        if divergence is not None:
            div = div - fft.rfftn(divergence, workers=-1)
        p = -div / self.k2
        for a in range(3):
            self.vel[a] = fft.irfftn(v[a] - 1j * self.k[a] * p, s=self.shape, workers=-1)

    def swirl(self, strength):
        """Vorticity confinement: gives back the small eddies that the coarse grid blurs."""
        d = [[np.gradient(self.vel[c], axis=a) for a in range(3)] for c in range(3)]
        w = np.stack([d[2][1] - d[1][2], d[0][2] - d[2][0], d[1][0] - d[0][1]])
        size = np.sqrt((w ** 2).sum(0))
        n = np.stack(np.gradient(size))
        n /= np.sqrt((n ** 2).sum(0)) + 1e-4
        self.vel += strength * np.stack([n[1] * w[2] - n[2] * w[1], n[2] * w[0] - n[0] * w[2],
                                         n[0] * w[1] - n[1] * w[0]])

    def step(self, lift=0.05, weight=0.0, swirl=0.25, cool=0.02, burn=0.03, thin=0.0, expansion=None, drag=0.0):
        """One step. Heat rises (``lift``), soot sinks (``weight``); heat goes down by ``cool`` and by its
        ``burn`` share, which turns into soot; ``thin`` is the share of soot lost."""
        self.vel[0] += lift * self.heat - weight * self.soot
        if swirl:
            self.swirl(swirl)
        self.vel *= self.edge * (1 - drag)
        self.project(expansion)
        at = self.grid - self.vel
        for a in range(3):
            self.vel[a] = map_coordinates(self.vel[a], at, order=1, mode="grid-wrap")
        # Cubic, or the billows blur away within a few steps.
        self.heat = np.clip(map_coordinates(self.heat, at, order=3, mode="grid-wrap", prefilter=True), 0, 3)
        self.soot = np.clip(map_coordinates(self.soot, at, order=3, mode="grid-wrap", prefilter=True), 0, 6)
        lost = np.minimum(self.heat, cool + burn * self.heat)
        self.heat -= lost
        self.soot = (self.soot + 0.8 * lost) * (1 - thin) * self.edge
        self.heat *= self.edge


# Heat -> light, linear RGB: the look of a petrol fire on film, not a black body, which would be all orange.
FIRE_HEAT = (0.0, 0.12, 0.26, 0.42, 0.60, 0.80, 1.05, 1.4)
FIRE_LIGHT = ((0, 0, 0), (0.05, 0.005, 0.001), (0.34, 0.040, 0.004), (0.85, 0.15, 0.012), (1.30, 0.36, 0.030),
              (1.60, 0.70, 0.085), (1.9, 1.15, 0.28), (2.3, 1.8, 0.9))


def picture(gas, soot_colour, sun=1.1, sky=0.35, dense=0.16, glow=0.5, fire_dense=0.10):
    """(linear rgb, alpha) of the gas, seen along +y with the sun above on the left.

    ``dense`` and ``fire_dense`` are the light that one cell of soot and of flame keeps back; ``glow`` is how much
    of the light of the fire the smoke around it scatters.
    """
    soot, heat = np.maximum(gas.soot, 0), np.maximum(gas.heat, 0)
    ext = dense * soot + fire_dense * np.clip(heat * 3, 0, 1)
    light = np.stack([np.interp(heat, FIRE_HEAT, [c[i] for c in FIRE_LIGHT]) for i in range(3)], -1).astype(np.float32)
    burning = np.clip(heat * 3, 0, 1)[..., None]
    # Light from above on the left and in front: running sums along z, x and y, mixed.
    top = np.cumsum(ext[::-1], 0)[::-1]
    left = np.cumsum(ext, 1)
    front = np.cumsum(ext, 2)
    lit = sun * np.exp(-0.45 * (0.8 * top + 0.35 * left + 0.35 * front)) + sky * np.exp(-0.18 * np.minimum(top, front))
    halo = np.stack([gaussian_filter(light[..., i] * burning[..., 0], 5) for i in range(3)], -1)
    smoke = np.asarray(soot_colour, np.float32) * lit[..., None] + glow * halo * 0.5
    source = smoke * (dense * soot)[..., None] + light * (fire_dense * burning)
    through = np.exp(-(front - ext))
    alpha = 1 - np.exp(-front[..., -1])
    keep = np.where(ext > 1e-6, (1 - np.exp(-ext)) / np.maximum(ext, 1e-6), 1.0)
    rgb = (source * (through * keep)[..., None]).sum(2)
    return (rgb / np.maximum(alpha, 1e-3)[..., None])[::-1], alpha[::-1]
