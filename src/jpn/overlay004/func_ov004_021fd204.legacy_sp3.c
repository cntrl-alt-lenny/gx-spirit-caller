#include "ov004_wifi.h"

void func_ov004_021fd204(void) {
    switch (func_ov004_021fc04c()) {
    case 1:
        func_ov004_021fbf74();
        break;
    case 7:
        data_ov004_02293a0c->channel = func_ov004_021fbd44();
        data_ov004_02293a0c->attempts = 0;
        data_ov004_02293a0c->state = 3;
        break;
    case 0:
        data_ov004_02293a0c->attempts = 0;
        data_ov004_02293a0c->state = 3;
        break;
    case 9:
        func_ov004_021fb844();
        break;
    case 3:
        break;
    default:
        func_02093b08();
        break;
    }
}
