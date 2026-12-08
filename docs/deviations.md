# Deviations from the original binary

The reimplemented C game core aims for binary equality with `CARMA2_HW.EXE` (see the Binary
Equivalence Goal in [AGENTS.md](../AGENTS.md)). This file records every intentional difference.
Each entry gives:

- **Where:** original address or symbol, and the source file.
- **What differs:** the observable or structural difference.
- **Why:** the reason it is kept (modernisation, a bug fix in original game code, platform substitution).
- **Pinned by:** the test that guards the new behaviour.

Unintentional non-exact matches are not listed here. They belong in the generated
[reccmp-gaps.md](reccmp-gaps.md) until their cause is known.

## Entries

_None recorded yet._ Candidates to document when they are decided:

- Action Replay movie export: the SDL3 QuickTime `.MOV` writer (`sdlmovie.c`, see `movie_tests.c`) is a deviation if it is replaced by a more modern format.
- Original game bugs that are fixed rather than reproduced: record the original bug and the fixed behaviour.
