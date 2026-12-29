#include "../game/power.h"
#include <nitro/pm.h>

extern int PMi_SetLCDPower(int mode, int a, int skip, int flag);

/* Announces the sleep, waits for the answer, switches the screens off and sends the sleep request.
 * flags (8 bits) and value (16 bits) come from PM_GoSleepMode. Returns 1 when another request runs,
 * else 0. */
int PMi_SendSleepStart(int flags, int value) {
    if (PMi_Lock() == 0) {
        return 1;
    }

    gPMi_SleepStartReceived = 0;
    PMi_SendPxiData(PM_WORD_FIRST | PM_WORD_LAST | PM_COMMAND(PM_SLEEP_START));

    while (gPMi_SleepStartReceived == 0) {
    }
    gPMi_SleepStartReceived = 0;
    gPMi_Command62Received = 0;
    PMi_SetLCDPower(0, 2, 0, 0); /* off, the power light to state 2, without waiting for it */

    PMi_SendPxiData((flags & 0xff) | (PM_WORD_FIRST | PM_COMMAND(PM_SLEEP)));
    PMi_SendPxiData((value & 0xffff) | (PM_WORD_LAST | PM_WORD_SECOND));
    return 0;
}
