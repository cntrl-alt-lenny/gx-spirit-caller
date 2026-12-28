#include "../game/power.h"
#include <nitro/pm.h>

/* Sets the pattern (8 bits) that PM_GetLEDPatternAsync asks for. Returns 1 when another request runs, else 0. */
int PMi_SendLEDPatternCommandAsync(int pattern, PowerCallback callback, int *out) {
    if (PMi_Lock() == 0) {
        return 1;
    }
    gPmiWork.callback = callback;
    gPmiWork.out = out;
    PMi_SendPxiData((pattern & 0xff) |
        (PM_WORD_FIRST | PM_WORD_LAST | PM_COMMAND(PM_SET_LED_PATTERN)));
    return 0;
}
