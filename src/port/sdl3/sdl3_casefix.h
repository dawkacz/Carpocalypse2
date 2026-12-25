#ifndef SDL3_CASEFIX_H
#define SDL3_CASEFIX_H

/* File names in any mix of upper and lower case, for systems other than Windows (sdl3_casefix.c). */

/* pPath with every part spelled as on the disk. Parts that are not there stay as they are. Reads each folder on the way.
 * The result is valid until the next call; for a path that is too long, or NULL, it is pPath itself. */
const char* carpocalypse2_fix_path_case(const char* pPath);

/* Whether a file that was not found is looked for in any mix of upper and lower case. Where the device does not want
 * that (gHost.match_path_case), CARPOCALYPSE2_CASEFIX=1 turns it on for files opened by name. */
int carpocalypse2_case_fix_enabled(void);

#endif
