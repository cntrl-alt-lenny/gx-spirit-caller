#include "../game/power.h"
#include <nitro/pm.h>

/* PMi_CommonCallback stores the answer in *pattern. Returns 1 when another request runs, else 0. */
int PM_GetLEDPatternAsync(int *pattern, PowerCallback callback, int *out) {
    if (PMi_Lock() == 0) {
        return 1;
    }
    gPmiWork.callback = callback;
    gPmiWork.out = out;
    gPmiWork.ledPattern = pattern;
    PMi_SendPxiData(PM_WORD_FIRST | PM_WORD_LAST | PM_COMMAND(PM_GET_LED_PATTERN));
    return 0;
}
