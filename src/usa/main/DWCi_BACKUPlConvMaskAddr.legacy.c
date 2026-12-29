#include "../game/dwc_backup.h"

void DWCi_BACKUPlConvMaskAddr(int shift, unsigned char *out) {
    int i = 0;
    unsigned int mask = 0xffffffffu ^ (0xffffffffu >> shift);
    int sh = i;

    for (; i < 4; i++) {
        out[i] = (unsigned char)(mask >> (0x18 - sh));
        sh += 8;
    }
}
