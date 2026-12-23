/* func_ov004_021f9c94: wireless callback for the search; restarts the scan. */

#include "ov004_wifi.h"

void func_ov004_021f9c94(Callback *arg) {
    ScanCallback *result = (ScanCallback *)arg;
    if (arg->errcode != 0) {
        return;
    }

    if (data_ov004_02293c40->state != 0) {
        if (arg->apiid == 2) {
            data_ov004_02293c40->state = 2;
        }
        return;
    }

    if (arg->apiid != 0x26) {
        return;
    }

    switch (arg->state) {
    case 5:
        if (data_ov004_02293c40->closed != 0) {
            func_ov004_021f99c0(result);
        } else {
            func_ov004_021f9af8(result);
        }
        func_ov004_021f9e50();
        break;
    case 4:
        func_ov004_021f9e50();
        break;
    default:
        func_02093bfc();
        break;
    }
}
