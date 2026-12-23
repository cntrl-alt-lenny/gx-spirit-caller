#include "ov004_wifi.h"
#include <nitro/wm_state.h>

void func_ov004_021f7f0c(void) {
    if (data_ov004_02293c2c == 0) {
        return;
    }
    while (WM_GetAllowedChannel() != 0x8000) {
    }
    func_ov004_021ff92c(&data_ov004_02293c2c);
}
