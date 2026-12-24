#include "ov004_wifi.h"
#include <nitro/wm_state.h>

void Ov004_FreeNetworks(void) {
    if (gOv004_NetworkSearch == 0) {
        return;
    }
    while (WM_GetAllowedChannel() != 0x8000) {
    }
    Ov004_FreeAndClear(&gOv004_NetworkSearch);
}
