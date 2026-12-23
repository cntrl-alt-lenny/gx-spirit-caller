#include "ov004_wifi.h"

int func_ov004_021fd778(void) {
    if (data_ov004_02293a0c->state == 1 || data_ov004_02293a0c->state == 0x1a ||
        data_ov004_02293a0c->state == 0x1d) {
        func_ov004_021fd7d8();
        func_ov004_021fbbcc();
        data_ov004_02293a0c->state = 2;
        return 1;
    }
    return 0;
}
