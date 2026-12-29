#include <nitro/wm_state.h>

extern void OS_GetMacAddress(unsigned char *out);

unsigned short WM_GetDispersionScanPeriod(void) {
    unsigned char mac[12];
    unsigned short sum;
    int i;

    OS_GetMacAddress(mac);
    for (i = 0, sum = 0; i < 6; i++) {
        sum += mac[i];
    }
    sum += *(int *)0x027ffc3c;
    sum = sum * 13;
    return sum % 10 + 30;
}
