#include "ov004_wifi.h"

void Ov004_AllocNetworks(void) {
    if (gOv004_NetworkSearch != 0) {
        return;
    }
    gOv004_NetworkSearch = Ov004_AllocCleared(0x1e60, 0x20);
}
