/* func_ov004_021f9a34: wireless callback for the search; restarts the scan. */

#include "ov004_wifi.h"

void func_ov004_021f9a34(Callback *arg) {
    ScanCallback *result = (ScanCallback *)arg;
    if (arg->errcode != 0) {
        return;
    }

    if (data_ov004_022939e0->state != 0) {
        if (arg->apiid == 2) {
            data_ov004_022939e0->state = 2;
        }
        return;
    }

    if (arg->apiid != 0x26) {
        return;
    }

    switch (arg->state) {
    case 5:
        if (data_ov004_022939e0->closed != 0) {
            func_ov004_021f9760(result);
        } else {
            func_ov004_021f9898(result);
        }
        func_ov004_021f9bf0();
        break;
    case 4:
        func_ov004_021f9bf0();
        break;
    default:
        func_02093b08();
        break;
    }
}
