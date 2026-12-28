"""Registry of all DATA/ writers and CLI entry."""
from generators import core, races, world
from lakeside.write import gen_lakeside
from track.write import gen_track
from vehicles.carfile import gen_car
from vehicles.images import gen_car_icons, gen_car_images

GENERATORS = [
    core.gen_prog_act,
    core.gen_general,
    core.gen_keymaps,
    world.gen_key_names,
    core.gen_fonts,
    core.gen_misc_strings,
    core.gen_options,
    core.gen_registry,
    core.gen_status_messages,
    core.gen_misc_pixelmaps,
    core.gen_interface_models,
    core.gen_scrollers,
    core.gen_powerups,
    core.gen_powerup_models,
    races.gen_opponents,
    races.gen_races,
    gen_track,
    gen_lakeside,
    world.gen_race_effects,
    gen_car,
    world.gen_ffb,
    world.gen_drones,
    world.gen_shade_tables,
    world.gen_materials,
    world.gen_peds,
    world.gen_interface_strings,
    core.gen_poly_fonts,
    core.gen_dr_fonts,
    world.gen_frontend,
    world.gen_credits,
    gen_car_images,
    gen_car_icons,
    core.gen_sound,
]

