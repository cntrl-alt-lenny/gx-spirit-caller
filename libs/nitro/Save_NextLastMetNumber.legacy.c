#include <nitro/types.h>

extern s32 gSaveGlobals;

/* Counts gSaveGlobals up and returns the new number. */
s32 Save_NextLastMetNumber(void) {
    return ++gSaveGlobals;
}
