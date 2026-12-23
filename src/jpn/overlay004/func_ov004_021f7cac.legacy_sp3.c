#include "ov004_wifi.h"
#include <nitro/wm_state.h>

void func_ov004_021f7cac(void) {
    if (data_ov004_022939cc == 0) {
        return;
    }
    while (WM_GetAllowedChannel() != 0x8000) {
    }
    func_ov004_021ff6cc(&data_ov004_022939cc);
}
