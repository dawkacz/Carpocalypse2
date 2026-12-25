/* Where the game's data comes from when it is not next to the program. */
#include "loading1.h"

#include "c2_string.h"

/* Writes the folder with the game's data to pSource_location (at least 256 characters) and returns 1. The original reads the
 * drive and folder of the CD from the registry, where its installer put them, and returns 0 when there is nothing. We have
 * no installer and no CD: everything is in DATA. That holds on Windows too, where a real installation of the game can be on
 * the same computer. */
int GetRegisterSourceLocation(char* pSource_location) {
    strcpy(pSource_location, "DATA");
    return 1;
}
