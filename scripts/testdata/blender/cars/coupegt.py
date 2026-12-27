"""COUPE with two stripes: the same car as ``coupe`` in the other stem's
livery, so that the two tell apart in a race and in the menus."""
import copy

import coupe
from coupe import GRID

NAME = "coupegt"
PAINTS = {**coupe.PAINTS, "body": (0xB4120C, "paint")}


def details(D_, car):
    coupe.details(D_, car)
    coupe.stripes(D_, car)


D = copy.copy(coupe.D)
D.details = details
regions, build = D.regions, D.build
