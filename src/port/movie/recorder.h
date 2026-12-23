#ifndef C2_MOVIE_RECORDER_H
#define C2_MOVIE_RECORDER_H

#include "c2_hooks.h"

/*
 * Action Replay recorder: takes the place of the QuickTime part of the game's own (video.c and movie.c), and writes
 * the movie with sdlmovie.c. The game's state machine around it (MovieRecordFrame, MovieRecordButtonPressed) is the
 * original. src/overrides.h lists the functions of the game that recorder.c defines.
 */

/* Writes the Action Replay banner frames; returns 0 on success (or when there is no banner), non-zero on error. */
int C2_HOOK_FASTCALL WriteBannerFrame(void);

/* Completes the `.MOV` file of the current recording (if any) and advances the movie counter when it wrote at
 * least one frame.  Idempotent. */
void C2_HOOK_FASTCALL MovieFinishOutput(void);

/* Number of frames written to the movie being recorded (banner frames included), or 0 when no movie is open. */
int C2_HOOK_FASTCALL MovieOutputFrameCount(void);

/* Records the closing banner and saves the movie.  Runs in the game's MovieStopRecordingIfNecessary. */
void C2_HOOK_FASTCALL MovieSaveRecording(void);

#endif
