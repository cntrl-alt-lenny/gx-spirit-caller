#include "ov004_wifi.h"

extern unsigned char data_ov004_02293938;

void func_ov004_021eba7c(void) {
    if (func_ov004_021feac4(1) != 0) {
        return;
    }
    if (data_ov004_02293938 == 0) {
        if (func_ov004_021e80e4() == 0) {
            return;
        }
    }
    func_ov004_021e34b0();
    if (data_ov004_02293938 == 0) {
        func_ov004_021fe9e4(3, 1, 1, 8);
    }
    func_ov004_021fe9e4(3, 0, 0x15, 8);
    func_ov004_021e7744(func_ov004_021eb958);
}
