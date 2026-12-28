#include "../game/power.h"
#include <nitro/pm.h>

/* code: 1 to 3 for the power light (PMi_SetLEDAsync), 4 to 9 for the screens' lights
 * (PM_SetBackLightAsync), 0xe for power off. Returns 1 when another request runs, else 0. */
int PM_SendUtilityCommandAsync(unsigned int code, PowerCallback callback, int *out) {
    if (PMi_Lock() == 0) {
        return 1;
    }
    gPmiWork.callback = callback;
    gPmiWork.out = out;
    PMi_SendPxiData(((code >> 16) & 0xff) | (PM_WORD_FIRST | PM_COMMAND(PM_UTILITY)));
    PMi_SendPxiData((code & 0xffff) | (PM_WORD_LAST | PM_WORD_SECOND));
    return 0;
}
