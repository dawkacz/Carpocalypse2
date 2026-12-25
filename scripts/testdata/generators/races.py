"""OPPONENT.TXT and career/network/ped race lists."""
from datatree import v
from lakeside.constants import TRACK_NAME as LAKESIDE
from track.constants import TRACK_LAPS
from vehicles.specs import LAKE_OPPONENTS, OPPONENTS, RACE_OPPONENTS

# Synthetic races: (name, race file, interface name, is boundary/mission,
# description).
# One race group: the front end (MainMenuInfunc) always lists four slots per
# group (race_index = 4 * group), three races then the boundary mission, so a
# shorter list would show LoadRaces' "END" terminator as a race name.
RACES = [
    ("Test Race One", "TESTTRK.TXT", "TESTTRK", 0, "A synthetic race for engine tests."),
    ("Lakeside Village", LAKESIDE + ".TXT", LAKESIDE, 0, "Round the lake, through the village. The plank bridge is shorter, and narrow."),
    ("Test Race Three", "TESTTRK.TXT", "TESTTRK", 0, "A synthetic race for engine tests."),
    ("Test Mission", "TESTTRK.TXT", "TESTTRK", 1, "A synthetic race for engine tests."),
]

def gen_opponents(t):
    """DATA/OPPONENT.TXT: LoadOpponents (loading2.c) reads a count, then per
    opponent: name, abbreviation, car name, strength 1-5, price, network
    availability (never/human/stiff/always), car file name and four
    description lines; the list must be closed by END."""
    lines = [v(len(OPPONENTS), "number of opponents")]
    for i, (name, abbrev, car, car_file) in enumerate(OPPONENTS):
        lines += [
            "// opponent %d" % i,
            name,
            abbrev,
            car,
            v(1 + i % 5, "strength rating"),
            v(1000 * (i + 1), "price"),
            v("always", "network availability"),
            v(car_file, "car file"),
            "Top speed: test",
            "Weight: test",
            "Acceleration: test",
            "A synthetic opponent for engine tests.",
        ]
    lines.append("END")
    t.text("OPPONENT.TXT", lines)
def gen_races(t):
    """DATA/RACES.TXT, NETRACES.TXT and PEDRACES.TXT: LoadRaces (loading2.c)
    picks one by race type through gRaces_file_names (loading.c): RACES.TXT
    for the career, NETRACES.TXT for most network game types (the network
    menu loads it as soon as it opens) and PEDRACES.TXT for the pedestrian
    one. All three get the same synthetic list. Each file has global opponent-count/nastiness ranges, then race records until
    END. A 'boundary' race closes a race group (the group's mission), so the
    last race is one. More than one race avoids the (count - 1) divisions the
    loader makes when interpolating per-race defaults."""
    lines = [
        v(0, "unused"),
        v(RACE_OPPONENTS, "opponent count, first race"),
        v(RACE_OPPONENTS, "opponent count, last race"),
        v("1,1", "opponent strength offset range"),
        v("3,3", "opponent strength span range"),
        v(0.5, "nastiness, first race"),
        v(1.0, "nastiness, last race"),
    ]
    for name, race_file, interface, boundary, description in RACES:
        # Named opponents start on the track's network start points (the
        # test track has none), the others on the grid with the player.
        against = LAKE_OPPONENTS if interface == LAKESIDE else []
        lines += [
            name,
            v(race_file, "race file"),
            v(interface, "interface name"),
            v(len(against) or RACE_OPPONENTS, "number of opponents"),
            v(len(against), "number of explicit opponents"),
            *[v(k, OPPONENTS[k][2]) for k in against],
            v(0.5, "opponent nastiness"),
            v(-1, "powerup exclusions (none; list ends with a negative)"),
            v(0, "no time awards"),
            v(boundary, "is boundary (mission) race"),
            v(0, "race type: classic (laps, peds or wasting)"),
            v("120,120,120", "initial timer, each skill level"),
            v(TRACK_LAPS, "number of laps"),
            v("100,100,100", "completion bonus"),
            v("100,100,100", "completion bonus, all peds"),
            v("100,100,100", "completion bonus, all opponents"),
            description,
            v(0, "expansion pack race"),
        ]
    lines.append("END")
    for name in ("RACES.TXT", "NETRACES.TXT", "PEDRACES.TXT"):
        t.text(name, lines)
