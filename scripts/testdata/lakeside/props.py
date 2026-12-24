"""Buildings and loose things on the lakeside track."""
from lakeside import layout as L


def standing(ground):
    """Placements (model, x, y, z, yaw) of the buildings and fixed props."""
    return [(b[0], b[1], ground.height(b[1], b[2]), b[2], b[3]) for b in L.BUILDINGS]
