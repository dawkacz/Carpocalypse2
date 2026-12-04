#ifndef CHECKRUN_H
#define CHECKRUN_H

/* Automated-run frame budget (port-only, not in the original game).
 *
 * C2_CHECK_FRAMES=<n> makes the game exit cleanly once it has drawn n frames in the stage under test, so a
 * script can tell "the data loaded and the game ran" from a fatal error, a crash or a hang without anyone
 * watching the window. The stage is a race when C2_RACE is set (the front end is skipped), otherwise the
 * front end. scripts/compat/check_original_data.py drives it against the original game data. */

/* State of one automated run. */
typedef struct tCheck_run {
    int frame_limit; /* frames to draw in the target stage before exiting; <= 0 disables the check */
    int want_race;   /* 1: count frames drawn while racing; 0: count frames drawn while a menu is up */
    int frames;      /* frames counted so far in the target stage */
} tCheck_run;

/* Set up pRun from the C2_CHECK_FRAMES and C2_RACE values (either may be NULL, i.e. unset). A missing,
 * empty, non-numeric or non-positive frame count disables the check. */
void CheckRunInit(tCheck_run* pRun, const char* pFrames_env, const char* pRace_env);

/* Count one presented frame. pRacing is gProgram_state.racing; pIn_menu is non-zero once the front end has
 * a current menu. Returns 1 exactly once, on the frame that reaches the limit, and 0 otherwise (always 0
 * when disabled). */
int CheckRunFrame(tCheck_run* pRun, int pRacing, int pIn_menu);

/* Name of the stage pRun counts, for the log line: "race" or "front end". */
const char* CheckRunStageName(const tCheck_run* pRun);

#endif /* CHECKRUN_H */
