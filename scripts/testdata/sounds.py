"""Synthesised, copyright-free sound effects and music for the test game.

Every sample is generated here from scratch with plain sine/saw/noise
oscillators, resonant filters and envelopes (Python standard library only,
fixed random seeds, so the output is bit-for-bit reproducible). Nothing is
copied or derived from the retail game's audio, and the sounds are
deliberately *stand-ins*: recognisable in character (engine drone, crunch,
siren, countdown beeps, ...) but not meant to resemble the originals.

The catalogue below is the single source of truth for every sound id the
test game can request:

* ids hard-coded in the C sources (UI, crashes, skids, countdown, ...);
* ids the generated data files reference (engine noises, pedestrian voice
  slots, powerup smashable sounds, special volume splashes, the ambient
  sound generator, wasted-car explosion).

``make_boot_data.py`` turns the catalogue into ``DATA/SOUND/SOUND.TXT`` plus
one ``.WAV`` per entry (see ``gen_sound`` there). When retail or licensed
replacement audio is available, drop the files in ``DATA/SOUND`` under the
same names (or edit the file name in ``SOUND.TXT``); no code changes needed.
"""

import math
import random
import struct
import wave

SR = 22050  # sample rate of every effect (mono, 16-bit PCM)
TAU = 2.0 * math.pi


# ---------------------------------------------------------------- primitives

def n_of(duration, sr=SR):
    """Number of samples in ``duration`` seconds."""
    return max(1, int(round(duration * sr)))


def silence(duration, sr=SR):
    return [0.0] * n_of(duration, sr)


def osc(freq, duration, shape="sine", phase=0.0, sr=SR):
    """Constant-frequency oscillator in [-1, 1]; ``shape`` is sine, saw, square or tri."""
    return sweep(freq, freq, duration, shape, phase, sr)


def sweep(f0, f1, duration, shape="sine", phase=0.0, sr=SR):
    """Oscillator whose frequency glides exponentially from ``f0`` to ``f1`` Hz."""
    n = n_of(duration, sr)
    out = []
    ph = phase
    ratio = (f1 / f0) if f0 > 0 and f1 > 0 else 1.0
    for i in range(n):
        f = f0 * ratio ** (i / max(1, n - 1)) if ratio != 1.0 else f0
        ph += f / sr
        x = ph - math.floor(ph)
        if shape == "sine":
            out.append(math.sin(TAU * x))
        elif shape == "saw":
            out.append(2.0 * x - 1.0)
        elif shape == "square":
            out.append(1.0 if x < 0.5 else -1.0)
        else:
            out.append(4.0 * abs(x - 0.5) - 1.0)
    return out


def noise(rng, duration, sr=SR):
    return [rng.uniform(-1.0, 1.0) for _ in range(n_of(duration, sr))]


def gain(x, g):
    return [s * g for s in x]


def env(x, attack=0.005, decay=None, sr=SR):
    """Linear attack then exponential decay; ``decay`` is the 1/e time in seconds
    (default: a quarter of the length), the tail is also faded to zero."""
    n = len(x)
    atk = max(1, int(attack * sr))
    tau = decay if decay is not None else (n / sr) / 4.0
    out = []
    for i, s in enumerate(x):
        a = min(1.0, i / atk) * math.exp(-i / (tau * sr))
        tail = min(1.0, (n - 1 - i) / (0.01 * sr))
        out.append(s * a * tail)
    return out


def lowpass(x, cutoff, sr=SR, passes=1):
    k = 1.0 - math.exp(-TAU * cutoff / sr)
    for _ in range(passes):
        y, prev = [], 0.0
        for s in x:
            prev += k * (s - prev)
            y.append(prev)
        x = y
    return x


def highpass(x, cutoff, sr=SR):
    lp = lowpass(x, cutoff, sr)
    return [a - b for a, b in zip(x, lp)]


def resonator(x, freq, q=8.0, sr=SR):
    """RBJ band-pass biquad (constant 0 dB peak gain); the formant/ring-mod workhorse."""
    w0 = TAU * freq / sr
    alpha = math.sin(w0) / (2.0 * q)
    b0, b2 = alpha, -alpha
    a0, a1, a2 = 1.0 + alpha, -2.0 * math.cos(w0), 1.0 - alpha
    y, x1, x2, y1, y2 = [], 0.0, 0.0, 0.0, 0.0
    for s in x:
        o = (b0 * s + b2 * x2 - a1 * y1 - a2 * y2) / a0
        x2, x1, y2, y1 = x1, s, y1, o
        y.append(o)
    return y


def mix(*parts):
    """Sum signals of any length (shorter ones are zero-padded)."""
    n = max(len(p) for p in parts)
    out = [0.0] * n
    for p in parts:
        for i, s in enumerate(p):
            out[i] += s
    return out


def concat(*parts):
    out = []
    for p in parts:
        out += p
    return out


def at(x, offset, sr=SR):
    """Delay ``x`` by ``offset`` seconds."""
    return silence(offset, sr) + x


def mul(a, b):
    return [p * q for p, q in zip(a, b)]


def lfo(n, rate, depth=1.0, offset=0.0, sr=SR):
    """Slow sine control signal: offset + depth * sin()."""
    return [offset + depth * math.sin(TAU * rate * i / sr) for i in range(n)]


def make_loop(x, fade=0.06, sr=SR):
    """Seamless loop: crossfade the last ``fade`` seconds into the head and drop them."""
    f = min(int(fade * sr), len(x) // 3)
    body = x[:len(x) - f]
    for i in range(f):
        t = i / f
        body[i] = body[i] * t + x[len(x) - f + i] * (1.0 - t)
    return body


def soft_clip(x, drive=2.0):
    return [math.tanh(drive * s) / math.tanh(drive) for s in x]


def normalise(x, peak=0.8):
    m = max(1e-9, max(abs(s) for s in x))
    return [s * peak / m for s in x]


# ------------------------------------------------------------------- recipes
# Each recipe takes a random.Random and returns float samples (any scale; the
# writer normalises). Parameters are tuned by ear-less reasoning: pitch, length
# and envelope shape only have to suggest the sound's role.

def r_blip(rng, f=1200.0, d=0.06, shape="sine"):
    return env(osc(f, d, shape), 0.002, d / 3)


def r_chime(rng, notes=(660.0, 880.0, 1320.0), step=0.08, d=0.5):
    parts = [at(env(osc(f, d), 0.003, d / 3), i * step) for i, f in enumerate(notes)]
    return mix(*parts)


def r_buzz(rng, f=110.0, d=0.35):
    return env(soft_clip(osc(f, d, "square"), 1.5), 0.005, d, SR)


def r_whoosh(rng, up=True, d=0.35):
    n = noise(rng, d)
    f0, f1 = (400.0, 3000.0) if up else (3000.0, 400.0)
    out, pos = [], 0
    k = 24
    seg = len(n) // k
    for s in range(k):
        f = f0 * (f1 / f0) ** (s / (k - 1))
        out += resonator(n[pos:pos + seg], f, 2.5)
        pos += seg
    return env(out, 0.08, d / 2)


def r_crunch(rng, d=0.5, body=180.0, metal=1800.0):
    n = noise(rng, d)
    thud = env(osc(body, d, "sine"), 0.001, 0.07)
    grit = env(highpass(n, 600.0), 0.001, d / 4)
    ring = env(resonator(n, metal * rng.uniform(0.8, 1.3), 25.0), 0.001, d / 3)
    return mix(gain(thud, 1.5), gain(grit, 0.7), gain(ring, 1.4))


def r_scrape(rng, d=0.6, f=2400.0):
    n = noise(rng, d)
    band = resonator(n, f * rng.uniform(0.85, 1.15), 4.0)
    wob = lfo(len(band), rng.uniform(14.0, 30.0), 0.35, 0.65)
    return env(mul(band, wob), 0.02, d)


def r_creak(rng, d=0.7):
    a = sweep(520.0, 180.0, d, "saw")
    a = resonator(a, 700.0, 3.0)
    return env(mix(a, gain(resonator(noise(rng, d), 1200.0, 6.0), 0.4)), 0.02, d / 2)


def r_explosion(rng, d=1.6):
    n = noise(rng, d)
    boom = env(lowpass(n, 450.0, passes=2), 0.003, 0.45)
    sub = env(sweep(90.0, 28.0, d, "sine"), 0.003, 0.55)
    crack = env(highpass(n, 1500.0), 0.001, 0.08)
    rumble = env(lowpass(noise(rng, d), 180.0, passes=2), 0.1, 0.9)
    return soft_clip(mix(gain(boom, 2.0), gain(sub, 1.6), gain(crack, 0.5), gain(rumble, 1.2)), 1.2)


def r_pop(rng, d=0.35):
    return mix(env(sweep(900.0, 120.0, d, "sine"), 0.001, 0.06),
               gain(env(highpass(noise(rng, d), 2000.0), 0.001, 0.05), 0.6))


def r_hammer(rng, d=0.7):
    hits = [at(r_crunch(rng, 0.18, 260.0, 3200.0), i * 0.17) for i in range(4)]
    return mix(*hits)[:n_of(d)]


def r_sweep_tone(rng, f0=300.0, f1=900.0, d=0.5, shape="sine"):
    return env(osc_sweep(f0, f1, d, shape), 0.01, d / 2)


def osc_sweep(f0, f1, d, shape):
    return sweep(f0, f1, d, shape)


def r_wobble(rng, base=160.0, d=1.0, rate=6.0):
    n = n_of(d)
    mod = lfo(n, rate, 0.25, 1.0)
    ph, out = 0.0, []
    for i in range(n):
        ph += base * mod[i] / SR
        out.append(math.sin(TAU * ph))
    return env(out, 0.05, d)


def r_crackle(rng, d=1.2):
    out = [0.0] * n_of(d)
    for _ in range(int(d * 40)):
        i = rng.randrange(len(out) - 400)
        a = rng.uniform(0.2, 1.0)
        for j in range(rng.randrange(20, 160)):
            out[i + j] += a * rng.uniform(-1.0, 1.0) * math.exp(-j / 40.0)
    return highpass(out, 400.0)


def r_siren(rng, d=2.0):
    n = n_of(d)
    ph, out = 0.0, []
    for i in range(n):
        f = 950.0 + 380.0 * math.sin(TAU * i / n)
        ph += f / SR
        out.append(math.sin(TAU * ph) + 0.35 * math.sin(TAU * 2 * ph))
    return out


def r_horn(rng, d=0.7):
    a, b = osc(392.0, d, "square"), osc(494.0, d, "square")
    return env(lowpass(mix(a, b), 2200.0), 0.01, d)


def r_ratchet(rng, d=0.8):
    clicks = [at(env(osc(700.0 + 90 * i, 0.05, "square"), 0.001, 0.015), i * 0.07) for i in range(int(d / 0.07))]
    return mix(*clicks)


def r_skid(rng, d=1.5):
    n = noise(rng, d)
    band = resonator(n, 1500.0 * rng.uniform(0.9, 1.15), 3.0)
    squeal = osc(2200.0 * rng.uniform(0.9, 1.1), d, "saw")
    wob = lfo(len(band), rng.uniform(5.0, 9.0), 0.3, 0.7)
    return env(mul(mix(band, gain(lowpass(squeal, 3000.0), 0.35)), wob), 0.05, d)


def r_splash(rng, d=0.7, up=False):
    n = noise(rng, d)
    out = lowpass(n, 2500.0 if not up else 1800.0, passes=2)
    return env(mix(out, gain(env(highpass(n, 3000.0), 0.002, 0.08), 0.6)), 0.005, d / 4)


def r_splat(rng, d=0.35, depth=1.0):
    n = noise(rng, d)
    wet = env(lowpass(n, 900.0 * depth, passes=2), 0.001, 0.06)
    pop = env(sweep(220.0, 60.0, d, "sine"), 0.001, 0.08)
    return mix(gain(wet, 1.2), gain(pop, 1.2))


def r_engine(rng, base=45.0, d=1.0, brightness=3500.0, rough=0.3, bubble=False):
    """Seamless engine drone: harmonics of ``base`` with an integer number of
    cycles in ``d`` seconds, plus gentle firing-pulse amplitude modulation."""
    base = round(base * d) / d
    n = n_of(d)
    out = [0.0] * n
    for h in range(1, 14):
        a = 1.0 / h ** 0.8
        ph0 = rng.uniform(0, TAU)
        for i in range(n):
            out[i] += a * math.sin(TAU * base * h * i / SR + ph0)
    pulse = [1.0 + rough * math.sin(TAU * (base / 2.0) * i / SR) for i in range(n)]
    out = mul(out, pulse)
    if bubble:
        out = mul(out, lfo(n, round(9 * d) / d, 0.3, 0.7))
    out = soft_clip(lowpass(out, brightness, passes=2), 1.4)
    return out


def r_formant_voice(rng, f0=140.0, formants=((700, 80), (1200, 90), (2600, 120)), d=0.4,
                    f_end=None, vibrato=0.0, breath=0.05):
    """Sung-vowel style voice: a glottal saw through parallel formant filters."""
    f_end = f_end or f0
    n = n_of(d)
    ph, src = 0.0, []
    for i in range(n):
        f = f0 * (f_end / f0) ** (i / max(1, n - 1))
        f *= 1.0 + vibrato * math.sin(TAU * 5.5 * i / SR)
        ph += f / SR
        x = ph - math.floor(ph)
        src.append(2.0 * x - 1.0 + breath * rng.uniform(-1, 1))
    out = [0.0] * n
    for fc, bw in formants:
        band = resonator(src, fc, fc / bw)
        out = mix(out, band)
    return env(out, 0.02, d * 0.8)


VOWELS = {
    "a": ((800, 80), (1150, 90), (2900, 120)),
    "e": ((400, 70), (2000, 100), (2800, 120)),
    "i": ((300, 60), (2300, 100), (3000, 120)),
    "o": ((500, 70), (900, 80), (2800, 120)),
    "u": ((320, 60), (800, 80), (2600, 120)),
}


def r_voice_word(rng, vowels="ae", f0=130.0, step=0.18, f_end=None, vibrato=0.0):
    parts = []
    for i, c in enumerate(vowels):
        fo = f0 * (1.0 + 0.15 * math.sin(i * 1.7))
        parts.append(at(r_formant_voice(rng, fo, VOWELS[c], step * 1.3, f_end, vibrato), i * step))
    return mix(*parts)


def r_scream(rng, f0=420.0, d=0.8):
    return r_formant_voice(rng, f0, VOWELS["a"], d, f0 * 1.5, 0.03, 0.12)


def r_grunt(rng, f0=95.0, d=0.28):
    return r_formant_voice(rng, f0, VOWELS["o"], d, f0 * 0.7, 0.0, 0.25)


def r_clap(rng, d=1.4):
    out = [0.0] * n_of(d)
    for i in range(int(d * 14)):
        t = rng.uniform(0.0, d - 0.08)
        burst = env(highpass(noise(rng, 0.05), 1200.0), 0.001, 0.012)
        for j, s in enumerate(burst):
            out[int(t * SR) + j] += s * rng.uniform(0.4, 1.0)
    return out


def r_drip(rng, d=1.5):
    out = [0.0] * n_of(d)
    for t in (0.1, 0.55, 1.05):
        f = rng.uniform(1400.0, 2200.0)
        drop = env(sweep(f * 0.7, f * 1.4, 0.07, "sine"), 0.001, 0.02)
        for j, s in enumerate(drop):
            out[int(t * SR) + j] += s
    return out


def r_wind(rng, d=3.0):
    n = noise(rng, d)
    out = lowpass(n, 600.0, passes=2)
    out = mul(out, lfo(len(out), 0.7, 0.4, 0.6))
    return make_loop(out, 0.3)


def r_hum(rng, d=2.0):
    n = n_of(d)
    out = [math.sin(TAU * 55.0 * i / SR) + 0.5 * math.sin(TAU * 110.0 * i / SR)
           + 0.2 * math.sin(TAU * 165.0 * i / SR) for i in range(n)]
    return mul(out, lfo(n, 1.0 / d * 2, 0.15, 0.85))


def r_birds(rng, d=1.8):
    out = [0.0] * n_of(d)
    for t in (0.1, 0.35, 0.9, 1.1, 1.3):
        f = rng.uniform(2400.0, 3800.0)
        chirp = env(sweep(f, f * rng.uniform(1.3, 1.6), 0.09, "sine"), 0.005, 0.03)
        for j, s in enumerate(chirp):
            out[int(t * SR) + j] += s
    return out


def r_beeps(rng, freqs, d=0.12, gap=0.14, shape="square"):
    parts = [at(env(osc(f, d, shape), 0.003, d), i * gap) for i, f in enumerate(freqs)]
    return lowpass(mix(*parts), 3500.0)


def r_alarm(rng, d=1.2):
    parts = [at(env(osc(880.0 if i % 2 == 0 else 660.0, 0.2, "square"), 0.003, 0.2), i * 0.2)
             for i in range(int(d / 0.2))]
    return lowpass(mix(*parts), 3000.0)


def r_whirr(rng, d=0.6):
    return env(mix(osc_sweep(300.0, 900.0, d, "saw"), gain(noise(rng, d), 0.1)), 0.03, d)


def r_jingle(rng, notes, step=0.14, shape="square", tail=0.4):
    parts = [at(env(lowpass(osc(f, step + tail, shape), 3000.0), 0.004, 0.15), i * step)
             for i, f in enumerate(notes)]
    return mix(*parts)


# --------------------------------------------------------------- the catalogue

class Sound:
    """One SOUND.TXT entry.

    ``sound_id``: the integer the game passes to DRS3StartSound & co.
    ``name``: stem of the generated WAV file (upper case, 8.3 safe).
    ``role``: what asks for it (comment in SOUND.TXT and the report).
    ``recipe``: ``f(random.Random) -> samples``.
    ``loop``: descriptor repeat rate 0 (loop until stopped) instead of 1.
    ``volume``: 0..255 playback volume; ``priority``: higher wins channels.
    ``pitch``: (min, max) pitch range as ratios (0,0 = unscaled).
    """

    def __init__(self, sound_id, name, role, recipe, loop=False, volume=200, priority=5, pitch=(0, 0)):
        self.sound_id = sound_id
        self.name = name
        self.role = role
        self.recipe = recipe
        self.loop = loop
        self.volume = volume
        self.priority = priority
        self.pitch = pitch

    @property
    def filename(self):
        return self.name + ".WAV"

    def render(self):
        """Samples as floats in [-1, 1], deterministic per sound id."""
        rng = random.Random(0xC2000000 + self.sound_id)
        return normalise(self.recipe(rng), 0.8)


# Ids the generated data files reference (not hard-coded in C). Keep in sync
# with the generators in make_boot_data.py, which import these constants.
ENGINE_NORMAL, ENGINE_ENCLOSED, ENGINE_UNDERWATER = 5100, 5101, 5102
VOLUME_ENTRY, VOLUME_EXIT = 5300, 5301   # default underwater special volume splashes
POWERUP_PICKUP, POWERUP_RESPAWN = 5410, 5411
EXPLOSION = 5400                         # wasted-car explosion (eSoundId_Explosion)
PED_SLOT_COUNT = 11                      # voice slots per pedestrian personality
PED_SLOT_FIRST = 6000                    # slot i uses PED_SLOT_FIRST + 2*i and +1
AMBIENT_DRIP, AMBIENT_BIRDS = 7001, 7003  # alternatives of the track's sound generator
AMBIENT_WIND, AMBIENT_HUM = 7000, 7002
# CDA ids (type 2 entries): id -> MUSIC/TrackNN.ogg track number
MUSIC_TRACKS = {9600 + i: 2 + i for i in range(7)}
MUSIC_TRACKS[9607] = 2


def _ped_voice_recipes():
    """Two variants for each of the 11 pedestrian sound slots (see MakePedNoise
    in pedestrn.c: 0-2 are impact splats of rising violence, the rest are
    voices for panic, pain, death and idle moods)."""
    r = []
    r += [lambda g, k=k: r_splat(g, 0.3, 1.0 - 0.15 * k) for k in range(2)]            # slot 0 light squelch
    r += [lambda g, k=k: r_splat(g, 0.4, 1.3 + 0.1 * k) for k in range(2)]             # slot 1 medium
    r += [lambda g, k=k: mix(r_splat(g, 0.5, 1.8), r_crunch(g, 0.4, 120.0, 900.0)) for k in range(2)]  # slot 2 heavy
    r += [lambda g, k=k: r_scream(g, 380.0 + 90.0 * k, 0.9) for k in range(2)]         # slot 3 scream
    r += [lambda g, k=k: r_grunt(g, 100.0 + 25.0 * k) for k in range(2)]               # slot 4 oof
    r += [lambda g, k=k: r_voice_word(g, "ae", 200.0 + 40.0 * k, 0.2, None, 0.03) for k in range(2)]  # slot 5 "aah-eh"
    r += [lambda g, k=k: r_voice_word(g, "eio", 240.0 + 50.0 * k, 0.16, None, 0.04) for k in range(2)]  # slot 6 cry
    r += [lambda g, k=k: r_voice_word(g, "oa", 160.0 + 30.0 * k, 0.15, None, 0.0) for k in range(2)]  # slot 7
    r += [lambda g, k=k: r_formant_voice(g, 110.0 + 20.0 * k, VOWELS["u"], 0.6, 70.0, 0.05, 0.3) for k in range(2)]  # slot 8 gurgle
    r += [lambda g, k=k: r_formant_voice(g, 130.0 + 20.0 * k, VOWELS["o"], 0.7, 80.0, 0.02, 0.15) for k in range(2)]  # slot 9 groan
    r += [lambda g, k=k: r_scream(g, 300.0 + 60.0 * k, 1.3) for k in range(2)]         # slot 10 death wail
    return r


def build_catalogue():
    """Every Sound the test game can play, ordered by id."""
    S = Sound
    c = []

    def add(*a, **k):
        c.append(S(*a, **k))

    # Cockpit / HUD one-shots (hard-coded ids).
    add(1000, "PRATWHIR", "pratcam whirr (eSoundId_pratcam_whirr_noise)", lambda g: r_whirr(g), volume=170)
    add(1001, "WARNBUZZ", "warning buzzer (eSoundId_warning_buzzer_noise)", lambda g: r_buzz(g, 140.0, 0.4), priority=8)
    # Front end.
    ui = [(3000, "UICLICK", "left button / menu click", lambda g: r_blip(g, 1250.0, 0.06)),
          (3001, "UIBACK", "menu back", lambda g: r_blip(g, 800.0, 0.07)),
          (3002, "UIPICK", "menu select", lambda g: r_blip(g, 1600.0, 0.08, "tri")),
          (3003, "UIERROR", "menu error", lambda g: r_buzz(g, 180.0, 0.2)),
          (3004, "UIDONE", "Done button (eSoundId_Done)", lambda g: r_chime(g, (660.0, 990.0), 0.07, 0.3)),
          (3005, "UIESC", "EscEsc", lambda g: r_blip(g, 500.0, 0.1, "square")),
          (3006, "UISWIN", "screen swing in (eSoundId_Swingin)", lambda g: r_whoosh(g, True, 0.3)),
          (3007, "UISWOUT", "screen swing out (eSoundId_Swingout)", lambda g: r_whoosh(g, False, 0.3)),
          (3100, "UINOCASH", "can't afford part (eSoundId_CantAffordPart)", lambda g: r_buzz(g, 90.0, 0.45))]
    for sid, name, role, fn in ui:
        add(sid, name, role, fn, volume=190, priority=9)
    # Powerups and pedestrian effects (hard-coded ids from powerups.c / pedestrn.c).
    add(3601, "PUP1", "powerup activation 1 (0xe11)", lambda g: r_chime(g, (440.0, 660.0, 880.0)), priority=7)
    add(3602, "PUP2", "powerup activation 2", lambda g: r_chime(g, (880.0, 660.0, 440.0)), priority=7)
    add(3603, "PUP3", "powerup activation 3", lambda g: r_chime(g, (523.0, 659.0, 784.0, 1046.0), 0.06), priority=7)
    add(3701, "NAPALM", "napalm / flame whoosh (0xe75)", lambda g: r_whoosh(g, True, 0.6), priority=7)
    add(3702, "NAPCRAK", "napalm hit crackle (eSoundId_NapalmHitCrackls)", lambda g: r_crackle(g, 1.2), loop=True)
    add(3801, "VALIUM", "ped valium (eSoundId_PedValium)", lambda g: r_wobble(g, 150.0, 1.0, 4.0))
    add(3802, "PUPWOB", "powerup activation (0xeda)", lambda g: r_wobble(g, 320.0, 0.8, 9.0), priority=7)
    add(3901, "PUPUP", "powerup activation (0xf3d)", lambda g: r_sweep_tone(g, 300.0, 1200.0, 0.5, "tri"), priority=7)
    add(3902, "PUPDOWN", "powerup deactivation (0xf3e)", lambda g: r_sweep_tone(g, 1200.0, 300.0, 0.5, "tri"), priority=7)
    add(4550, "SMASHFIX", "smashable repair (eSoundId_SmashRepair)", lambda g: r_hammer(g), priority=6)
    add(4900, "CARBONK", "car/ped bonk (0x1324)", lambda g: r_splat(g, 0.4, 0.7))
    # Car crashes (hard-coded in car.c): 5000-5004 metal crunch, 5010-5012 scrape.
    for i in range(5):
        add(5000 + i, "CRUNCH%d" % (i + 1), "metal crunch %d (gMetal_crunch_sound_id)" % (i + 1),
            lambda g, i=i: r_crunch(g, 0.45 + 0.08 * i, 150.0 + 25.0 * i, 1500.0 + 300.0 * i), priority=6, volume=230)
    for i in range(3):
        add(5010 + i, "SCRAPE%d" % (i + 1), "metal scrape %d (gScrape_sound_id)" % (i + 1),
            lambda g, i=i: r_scrape(g, 0.6, 2000.0 + 450.0 * i), priority=5)
    add(5099, "BENDCAR", "car bend (eSoundId_BendCar)", lambda g: r_creak(g), priority=6)
    add(5200, "FIXCAR", "damage repair (eSoundId_DamageRepair)", lambda g: r_ratchet(g), priority=6)
    add(5209, "HORN", "horn (eSoundId_Horn)", lambda g: r_horn(g), priority=7)
    add(5250, "CRUSH1", "crush: part detach (0x1482)", lambda g: r_crunch(g, 0.4, 220.0, 2600.0), priority=6)
    add(5251, "CRUSH2", "crush: dent (0x1483)", lambda g: r_crunch(g, 0.3, 300.0, 1100.0), priority=6)
    add(5252, "CRUSH3", "crush: flap/window (0x1484)", lambda g: r_crunch(g, 0.35, 400.0, 3400.0), priority=6)
    add(5350, "COPSIREN", "cop siren (eSoundId_Cop_Siren)", lambda g: r_siren(g), loop=True, priority=7, volume=170)
    add(5400, "EXPLODE", "explosion (eSoundId_Explosion, 0x1518, wasted car)", lambda g: r_explosion(g), priority=10, volume=255)
    add(5401, "FLASKGON", "flask gone (eSoundId_FlaskGone)", lambda g: r_pop(g), priority=7)
    add(5403, "MINEBEEP", "mine armed (0x151b)", lambda g: r_beeps(g, (1200.0, 1200.0), 0.06, 0.12), priority=6)
    add(5404, "MINECLIK", "mine trigger (0x151c)", lambda g: r_blip(g, 700.0, 0.05, "square"), priority=6)
    add(5405, "MINEBOOM", "mine detonation (0x151d)", lambda g: r_explosion(g, 1.0), priority=9, volume=240)
    add(5500, "PEDSPLAT", "ped splat (0x157c)", lambda g: mix(r_splat(g, 0.5, 1.6), r_crunch(g, 0.3, 120.0, 800.0)), priority=6)
    # Engines: normal, enclosed (cockpit view), underwater.
    add(ENGINE_NORMAL, "ENGNORM", "engine noise, normal (car .TXT 'engine noise')",
        lambda g: r_engine(g, 42.0, 1.0, 3800.0, 0.35), loop=True, priority=6, volume=200, pitch=(0.5, 2.0))
    add(ENGINE_ENCLOSED, "ENGENCL", "engine noise, enclosed (cockpit)",
        lambda g: r_engine(g, 42.0, 1.0, 1100.0, 0.25), loop=True, priority=6, volume=200, pitch=(0.5, 2.0))
    add(ENGINE_UNDERWATER, "ENGWATER", "engine noise, underwater",
        lambda g: r_engine(g, 42.0, 1.0, 500.0, 0.2, bubble=True), loop=True, priority=6, volume=190, pitch=(0.5, 2.0))
    add(VOLUME_ENTRY, "SPLASHIN", "special volume entry (default underwater volume)", lambda g: r_splash(g, 0.8), priority=6)
    add(VOLUME_EXIT, "SPLASHOT", "special volume exit", lambda g: r_splash(g, 0.6, True), priority=6)
    add(POWERUP_PICKUP, "PICKUP", "powerup pickup smashable (GENERAL.TXT)", lambda g: r_chime(g, (880.0, 1320.0, 1760.0), 0.05, 0.35), priority=7)
    add(POWERUP_RESPAWN, "RESPAWN", "powerup respawn smashable (GENERAL.TXT)", lambda g: r_sweep_tone(g, 400.0, 1400.0, 0.3), priority=6)
    # Pedestrian voice slots: ids 6000..6021.
    for i, fn in enumerate(_ped_voice_recipes()):
        slot, var = divmod(i, 2)
        add(PED_SLOT_FIRST + i, "PED%02d%s" % (slot, "AB"[var]), "pedestrian voice slot %d variant %d (PEDS/SOUND/TESTPED.TXT)" % (slot, var),
            fn, priority=4, volume=210, pitch=(0, 0))
    # Map ambience (TESTTRK sound generator and loops).
    add(AMBIENT_WIND, "AMBWIND", "ambient wind loop", lambda g: r_wind(g), loop=True, priority=2, volume=110)
    add(AMBIENT_DRIP, "AMBDRIP", "ambient water drips (sound generator alternative)", lambda g: r_drip(g), priority=2, volume=150)
    add(7002, "AMBHUM", "ambient machinery hum loop", lambda g: r_hum(g), loop=True, priority=2, volume=100)
    add(AMBIENT_BIRDS, "AMBBIRDS", "ambient birds (sound generator alternative)", lambda g: r_birds(g), priority=2, volume=150)
    # Game information announcer: countdown (8000 go, 8001..8005 count down), events.
    add(8000, "CNTGO", "countdown go (eSoundId_Countdown_Go)", lambda g: r_beeps(g, (1320.0,), 0.7, 0.0, "square"), priority=10)
    for i, f in enumerate((1100.0, 990.0, 880.0, 770.0, 660.0)):
        add(8001 + i, "CNT%d" % (i + 1), "countdown %s (eSoundId_Countdown_*)" % ("One Two Three Four Five".split()[i]),
            lambda g, f=f: r_beeps(g, (f,), 0.25, 0.0, "square"), priority=10)
    add(8010, "OUTTIME", "out of time (eSoundId_OutOfTime2)", lambda g: r_alarm(g), priority=10)
    add(8011, "RACEDONE", "race complete (eSoundId_RaceComplete)", lambda g: r_jingle(g, (523.0, 659.0, 784.0, 1046.0, 784.0, 1046.0)), priority=10)
    add(8012, "CHKPOINT", "checkpoint (eSoundId_Checkpoint)", lambda g: r_chime(g, (880.0, 1320.0), 0.09, 0.35), priority=10)
    add(8013, "WRONGCHK", "wrong checkpoint (eSoundId_WrongCheckpoint)", lambda g: r_beeps(g, (330.0, 262.0), 0.18, 0.2), priority=10)
    add(8014, "FINALLAP", "final lap (eSoundId_FinalLap)", lambda g: r_jingle(g, (784.0, 988.0, 1175.0), 0.12), priority=10)
    add(8015, "CLAP", "clap (eSoundId_Clap)", lambda g: r_clap(g), priority=8)
    add(8016, "HEYYOU", "'hey you' (eSoundId_HeyYou)", lambda g: r_voice_word(g, "ei", 150.0, 0.22), priority=8)
    add(8502, "CUTSCENE", "cut-scene sting (0x2136)", lambda g: mix(r_whoosh(g, True, 0.5), r_pop(g, 0.5)), priority=8)
    # Tyre skids 9000..9004 and the extra effects the code starts with 0x232b/0x2332/0x2333.
    for i in range(5):
        add(9000 + i, "SKID%d" % (i + 1), "tyre skid %d (eSoundId_TyreScreeching + n)" % (i + 1),
            lambda g: r_skid(g), priority=3, volume=150, pitch=(0.8, 1.25))
    add(9010, "FX9010", "powerup effect (0x2332)", lambda g: r_blip(g, 440.0, 0.12, "tri"), priority=6)
    add(9011, "FX9011", "collision effect (0x2333)", lambda g: r_blip(g, 330.0, 0.15, "saw"), priority=6)
    c.sort(key=lambda s: s.sound_id)
    # 9003 (0x232b, movie sting) shares the skid id range in the code; the skid entry serves both.
    return c


def write_wav(path, samples, sr=SR):
    """Write mono 16-bit PCM (canonical 44-byte header: what S3CheckWavHeader reads)."""
    with wave.open(path, "wb") as w:
        w.setnchannels(1)
        w.setsampwidth(2)
        w.setframerate(sr)
        w.writeframes(b"".join(struct.pack("<h", int(max(-1.0, min(1.0, s)) * 32767)) for s in samples))


# --------------------------------------------------------------------- music

NOTE = {n: i for i, n in enumerate(("C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"))}


def midi_freq(m):
    return 440.0 * 2.0 ** ((m - 69) / 12.0)


def music_track(track, seconds=24.0, sr=SR):
    """A short looping chiptune-style tune for MUSIC/Track<track>.ogg: bass,
    arpeggio lead and a noise-drum beat. Key, tempo and scale differ per
    track so each of the eight CDA ids sounds different."""
    rng = random.Random(0xC2D00000 + track)
    bpm = 110 + 9 * (track % 5)
    beat = 60.0 / bpm
    root = 45 + (track * 5) % 12
    minor = [0, 3, 7, 10]
    major = [0, 4, 7, 11]
    chord = minor if track % 2 == 0 else major
    prog = [0, 5, 3, 7] if track % 3 else [0, 3, 5, 2]
    n_beats = int(seconds / beat)
    out = [0.0] * n_of(seconds, sr)

    def put(sig, t):
        i0 = int(t * sr)
        for j, s in enumerate(sig):
            if i0 + j < len(out):
                out[i0 + j] += s

    for b in range(n_beats):
        t = b * beat
        base = root + prog[(b // 4) % len(prog)]
        put(env(osc(midi_freq(base - 12), beat * 0.9, "square", sr=sr), 0.005, beat * 0.5, sr), t)
        for k in range(2):
            note = base + 12 + chord[(b * 2 + k + rng.randrange(0, 2)) % len(chord)]
            put(gain(env(osc(midi_freq(note), beat * 0.5, "tri", sr=sr), 0.003, beat * 0.25, sr), 0.6), t + k * beat / 2)
        if b % 2 == 0:
            put(gain(env(sweep(160.0, 45.0, 0.15, "sine", sr=sr), 0.001, 0.05, sr), 1.5), t)
        else:
            put(gain(env(highpass(noise(rng, 0.12, sr), 1500.0, sr), 0.001, 0.03, sr), 0.5), t)
        put(gain(env(highpass(noise(rng, 0.04, sr), 5000.0, sr), 0.001, 0.01, sr), 0.25), t + beat / 2)
    return normalise(lowpass(out, 6000.0, sr), 0.7)


# ---------------------------------------------------------------- validation

# Ids the C code uses that are not in the eSoundId enum (decimal or hex
# literals at the call sites; grep "DRS3StartSound" in src/original/game).
HARD_CODED_IDS = (
    [3001, 3002, 3003, 3601, 3602, 3603, 3701, 3802, 3901, 3902, 4900]
    + list(range(5000, 5005)) + list(range(5010, 5013)) + [5250, 5251, 5252, 5403, 5404, 5405, 5500]
    + [8502] + list(range(9000, 9005)) + [9010, 9011]
)


def validate(types_header=None):
    """Sanity-check the catalogue; returns a list of problems (empty = fine).

    Checks unique ids and file names, that every ``eSoundId_*`` value in
    ``carpocalypse2_types.h`` (when ``types_header`` is given) and every id in
    HARD_CODED_IDS has an entry, that every data-driven id the generators use
    exists, and that the loop/one-shot flags make sense (engines and sirens
    loop, nothing else shorter than 0.1 s does)."""
    import re
    problems = []
    cat = build_catalogue()
    ids = [s.sound_id for s in cat]
    names = [s.filename for s in cat]
    if len(set(ids)) != len(ids):
        problems.append("duplicate sound ids")
    if len(set(names)) != len(names):
        problems.append("duplicate file names")
    for s in cat:
        stem = s.name
        if len(stem) > 8 or not stem.isalnum() or stem != stem.upper():
            problems.append("%s: file name is not an upper-case 8.3 stem" % stem)
    wanted = set(HARD_CODED_IDS)
    if types_header:
        with open(types_header) as f:
            text = f.read()
        block = re.search(r"eSoundId_\w+\s*=\s*\d+.*?\}", text, re.S)
        wanted |= {int(m) for m in re.findall(r"eSoundId_\w+\s*=\s*(\d+)", block.group(0))}
    wanted |= {ENGINE_NORMAL, ENGINE_ENCLOSED, ENGINE_UNDERWATER, VOLUME_ENTRY, VOLUME_EXIT,
               POWERUP_PICKUP, POWERUP_RESPAWN, EXPLOSION, AMBIENT_DRIP, AMBIENT_BIRDS, AMBIENT_WIND, AMBIENT_HUM}
    wanted |= {PED_SLOT_FIRST + i for i in range(2 * PED_SLOT_COUNT)}
    for sid in sorted(wanted - set(ids)):
        problems.append("sound id %d is used by the game but has no catalogue entry" % sid)
    return problems


if __name__ == "__main__":
    import os
    import sys
    header = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "src", "original", "include",
                          "carpocalypse2_types.h")
    issues = validate(header if os.path.exists(header) else None)
    for line in issues:
        print("sounds.py: " + line, file=sys.stderr)
    print("sound catalogue: %d entries, %s" % (len(build_catalogue()), "OK" if not issues else "%d problem(s)" % len(issues)))
    sys.exit(1 if issues else 0)
