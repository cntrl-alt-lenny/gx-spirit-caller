#include <nitro/wm_state.h>
#include "game/shared_work.h"

extern void OS_GetMacAddress(unsigned char *out);

/* A time to scan one channel, 30 to 39, that differs from console to console and from call to
 * call. */
unsigned short WM_GetDispersionScanPeriod(void) {
    unsigned char mac[12];
    unsigned short sum;
    int i;

    OS_GetMacAddress(mac);
    for (i = 0, sum = 0; i < 6; i++) {
        sum += mac[i];
    }
    sum += FRAME_COUNT;
    sum = sum * 13;
    return sum % 10 + 30;
}
