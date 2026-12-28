#include <nitro/types.h>

extern s32 data_020c3f48;

/* Counts data_020c3f48 up and returns the new number. */
s32 Save_NextLastMetNumber(void) {
    return ++data_020c3f48;
}
