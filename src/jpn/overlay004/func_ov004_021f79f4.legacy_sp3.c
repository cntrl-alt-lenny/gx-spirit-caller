/* func_ov004_021f79f4: callback for the wireless scan. */

#include "ov004_wifi.h"

void func_ov004_021f79f4(ScanCallback *result) {
    if (result->errcode != 0) {
        return;
    }
    if (data_ov004_022939cc->stopped != 0) {
        return;
    }
    if (result->apiid != 0x26) {
        return;
    }

    switch (result->state) {
    case 5:
        func_ov004_021f77d4(result);
        func_ov004_021f7b88();
        break;
    case 4:
        func_ov004_021f7b88();
        break;
    default:
        func_02093b08();
        break;
    }
}
