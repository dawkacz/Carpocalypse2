# Pedestrians

Eight people for the synthetic test data: a clerk, a woman in a summer dress, a builder, a jogger, a granny, a farmer,
a tourist and a punk. Each folder has

- `<name>.obj`: one object per bone, in metres, x to the person's left, y up, z to the front, about 1,500 triangles;
  the `# joint` lines say where each bone turns;
- `skin.png`: the one picture that all of it wears, 512 x 512.

`scripts/testdata/blender/peds/build.py [NAME ...]` makes them: `figure.py` has the body and its clothes, `people.py`
who wears what. The picture is baked from a finer model with folds, seams, hair and a face, under a soft sky. Everything
is an original design.

`scripts/testdata/peds.py` turns them into the game's files with nothing but Python's standard library, and makes the
moves: standing about, walking, running, panic, flying through the air, lying, getting up. All eight have the same
bones, so they share the moves.
