#include "ov004_wifi.h"

extern u8 data_ov004_02293930;
extern u8 data_ov004_02293934;

void func_ov004_021eb490(void) {
    if (data_ov004_02293930 != 0 || data_ov004_02293934 == 0) {
        if (func_ov004_021e80e4() == 0) {
            return;
        }
    }
    func_ov004_021fed98(0);
    func_ov004_021ff5d4(0, 0x15);
    if (data_ov004_02293934 == 0) {
        func_ov004_021e35dc();
        func_ov004_021ff5d4(1, 1);
    }
    func_ov004_021e7730(0, 1);
    if (data_ov004_02293930 != 0) {
        func_ov004_021e7744(func_ov004_021eb438);
        return;
    }
    if (data_ov004_02293934 == 0) {
        func_ov004_021ff5d4(1, 1);
        func_ov004_021e7744(func_ov004_021ea130);
        return;
    }
    func_ov004_021e7744(func_ov004_021ea4c4);
}
