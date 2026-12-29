#include "../game/wireless_scan.h"

extern unsigned char gWcmRssiRingIndex;
extern unsigned char gWcmRssiHistory[];

int WCMi_GetRssiAverage(void) {
    int sum = 0;
    int i;
    unsigned char count = gWcmRssiRingIndex;

    if (count > 16) {
        for (i = 0; i < 16; i++) {
            sum += gWcmRssiHistory[i];
        }
        sum = sum / 16;
    } else if (count != 0) {
        for (i = 0; i < count; i++) {
            sum += gWcmRssiHistory[i];
        }
        sum = sum / count;
    }
    return sum & 0xff;
}
