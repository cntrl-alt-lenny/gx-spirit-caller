#include "ov004_wifi.h"

int func_ov004_021fd9d8(void) {
    if (data_ov004_02293c6c->state == 1 || data_ov004_02293c6c->state == 0x1a ||
        data_ov004_02293c6c->state == 0x1d) {
        func_ov004_021fda38();
        func_ov004_021fbe2c();
        data_ov004_02293c6c->state = 2;
        return 1;
    }
    return 0;
}
