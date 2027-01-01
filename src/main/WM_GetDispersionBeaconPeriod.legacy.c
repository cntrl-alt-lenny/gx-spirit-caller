#include "game/wm_operations.h"
#include "game/shared_work.h"

extern void OS_GetMacAddress(unsigned char *out);

/* A time between two beacons, 200 to 219, that differs from console to console and from call to
 * call. */
unsigned short WM_GetDispersionBeaconPeriod(void) {
    unsigned char mac[12];
    unsigned short sum;
    int i;

    OS_GetMacAddress(mac);
    for (i = 0, sum = 0; i < 6; i++) {
        sum += mac[i];
    }
    sum += FRAME_COUNT;
    sum = sum * 7;
    return sum % 20 + 200;
}
