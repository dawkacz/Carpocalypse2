#include "checkrun.h"

#include <stdlib.h>

void CheckRunInit(tCheck_run* pRun, const char* pFrames_env, const char* pRace_env) {
    char* end;
    long limit;

    pRun->frame_limit = 0;
    pRun->want_race = pRace_env != NULL && pRace_env[0] != '\0';
    pRun->frames = 0;
    if (pFrames_env == NULL || pFrames_env[0] == '\0') {
        return;
    }
    limit = strtol(pFrames_env, &end, 10);
    /* Reject trailing junk and absurd values rather than guessing: a typo must not turn into a run that
     * exits after the wrong number of frames (or never). */
    if (*end != '\0' || limit <= 0 || limit > 1000000) {
        return;
    }
    pRun->frame_limit = (int)limit;
}

int CheckRunFrame(tCheck_run* pRun, int pRacing, int pIn_menu) {
    int counts;

    if (pRun->frame_limit <= 0 || pRun->frames >= pRun->frame_limit) {
        return 0;
    }
    /* Loading screens also present frames; only frames of the stage under test count, so a slow load
     * cannot use up the budget before the menu or race is actually running. */
    counts = pRun->want_race ? pRacing != 0 : (pRacing == 0 && pIn_menu != 0);
    if (!counts) {
        return 0;
    }
    pRun->frames++;
    return pRun->frames == pRun->frame_limit;
}

const char* CheckRunStageName(const tCheck_run* pRun) {
    return pRun->want_race ? "race" : "front end";
}
