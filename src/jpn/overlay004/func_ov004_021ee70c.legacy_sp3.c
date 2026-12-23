#include "ov004_wifi.h"

void func_ov004_021ee70c(void) {
    if (func_ov004_021feac4(1) != 0) {
        return;
    }
    if (func_ov004_021feac4(0) != 0) {
        return;
    }
    func_ov004_021e59e4();
    func_ov004_021f8988(0x14);
    if (data_ov004_02293958->length == 0) {
        func_ov004_021e5980(0);
    }
    if (data_ov004_02293958->length == 0x20) {
        func_ov004_021e596c(0);
    }
    func_ov004_021e7744(func_ov004_021ee6e0);
}
