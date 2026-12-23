#include "ov004_wifi.h"

void func_ov004_021ed168(void) {
    if (func_ov004_021feac4(1) != 0) {
        return;
    }
    if (data_ov004_02293954->confirmed != 0) {
        func_ov004_021e34b0();
    } else {
        func_ov004_021e340c();
    }
    func_ov004_021fe9e4(3, 1, 1, 8);
    func_ov004_021fe9e4(3, 0, 0x1d, 8);
    func_ov004_021e7744(func_ov004_021ecf44);
}
