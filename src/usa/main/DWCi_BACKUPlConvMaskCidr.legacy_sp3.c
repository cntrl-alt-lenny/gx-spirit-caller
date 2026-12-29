#include "../game/dwc_backup.h"

int DWCi_BACKUPlConvMaskCidr(unsigned char *p) {
    int count, i;

    for (count = i = 0; i < 4; i++) {
        unsigned char b = p[i];
        int j;

        for (j = 0; j < 8; j++) {
            if ((b >> j) & 1) {
                count++;
            }
        }
    }
    return count & 0xff;
}
