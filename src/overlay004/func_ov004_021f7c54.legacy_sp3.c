/* func_ov004_021f7c54: callback for the wireless scan. */

#include "ov004_wifi.h"

void func_ov004_021f7c54(ScanCallback *result) {
    if (result->errcode != 0) {
        return;
    }
    if (data_ov004_02293c2c->stopped != 0) {
        return;
    }
    if (result->apiid != 0x26) {
        return;
    }

    switch (result->state) {
    case 5:
        func_ov004_021f7a34(result);
        func_ov004_021f7de8();
        break;
    case 4:
        func_ov004_021f7de8();
        break;
    default:
        func_02093bfc();
        break;
    }
}
