#include "../game/wireless_scan.h"

extern unsigned char gWcmRssiRingIndex;
extern unsigned char gWcmRssiHistory[];

void WCMi_ShelterRssi(int sample) {
    unsigned char val;
    if (sample & 2) {
        val = (unsigned char)(sample >> 2);
    } else {
        val = (unsigned char)((sample >> 2) + 0x19);
    }
    int count = gWcmRssiRingIndex;
    gWcmRssiHistory[count % 16] = val;
    if ((unsigned int)count < 16) {
        gWcmRssiRingIndex = (unsigned char)(count + 1);
    } else {
        gWcmRssiRingIndex = (unsigned char)((count + 1) % 16 + 16);
    }
}
