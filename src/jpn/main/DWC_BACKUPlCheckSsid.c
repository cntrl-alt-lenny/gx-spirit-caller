#include "../game/dwc_backup.h"

int DWC_BACKUPlCheckSsid(const unsigned char *buf) {
    int i;

    for (i = 0; i < 32; i++) {
        if (buf[i] != 0) {
            return 1;
        }
    }
    return 0;
}
