/* Text files that are encoded, each line as '@' and what EncodeFile (0x00490840) made of it.
 *
 * The game's data is plain text, and DATA/ACTORS/PROG.ACT says so (LoadGeneralParameters). Without that file the game wants
 * encoded files, but the retail game has lost the part that reads them: it passes over their lines like over comments. */
#include "c2_fn.h"
#include "loading1.h"
#include "packfile.h"
#include "utility.h"

#include <string.h>

extern int gDecode_thing; /* '@' when files have to be encoded, 0 when they are plain */

/* The next character that is not one of pSkip, left in the file; -1 at its end. */
static int PeekPast(FILE* pF, const char* pSkip) {
    int ch;

    do {
        ch = PFfgetc(pF);
    } while (ch > 0 && strchr(pSkip, ch) != NULL);
    if (ch != -1) {
        PFungetc(ch, pF);
    }
    return ch;
}

/* GetALineWithNoPossibleService, 0x00490f30: the next line of pF that is not empty and not a comment, in pS (256
 * characters). Returns pS, or NULL at the end of the file. This one decodes lines, when the files are encoded. */
char* C2_HOOK_FASTCALL GetALineWithNoPossibleService(FILE* pF, char* pS) {
    char line[256];

    while (gDecode_thing == '@' && PeekPast(pF, " \t\r\n") == '@') {
        if (PFfgets(line, sizeof(line), pF) == NULL) {
            break;
        }
        DecodeLine2(line + 1); /* without the line's end */
        /* As the original does after each line, so that PFfeof is true after the last one. */
        PeekPast(pF, "\r\n");
        if (line[1] != '\0' && line[1] != '/') {
            return strcpy(pS, line + 1);
        }
    }
    return GetALineWithNoPossibleService__original(pF, pS);
}
