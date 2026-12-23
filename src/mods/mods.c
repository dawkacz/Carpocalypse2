/* What all mods share: see mods.h. */
#include "mods.h"

#include <stdlib.h>

int C2_HOOK_FASTCALL Mods_SwitchedOn(const char* pVariable) {
    const char* value = getenv(pVariable);

    if (value != NULL && value[0] != '\0') {
        return atoi(value) > 0;
    }
    value = getenv("C2_CLASSIC");
    return value == NULL || atoi(value) <= 0;
}
