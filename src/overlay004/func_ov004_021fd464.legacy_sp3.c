#include "ov004_wifi.h"

void func_ov004_021fd464(void) {
    switch (func_ov004_021fc2ac()) {
    case 1:
        func_ov004_021fc1d4();
        break;
    case 7:
        data_ov004_02293c6c->channel = func_ov004_021fbfa4();
        data_ov004_02293c6c->attempts = 0;
        data_ov004_02293c6c->state = 3;
        break;
    case 0:
        data_ov004_02293c6c->attempts = 0;
        data_ov004_02293c6c->state = 3;
        break;
    case 9:
        func_ov004_021fbaa4();
        break;
    case 3:
        break;
    default:
        func_02093bfc();
        break;
    }
}
