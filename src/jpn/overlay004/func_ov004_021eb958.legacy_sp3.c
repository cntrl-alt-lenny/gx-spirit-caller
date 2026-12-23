#include "ov004_wifi.h"

extern unsigned char data_ov004_02293938;

void func_ov004_021eb958(void) {
    if (func_ov004_021feac4(0) != 0) {
        return;
    }
    if (data_ov004_02293938 == 0) {
        if (func_ov004_021feac4(1) != 0) {
            return;
        }
    }
    if (func_ov004_021e343c() == 0) {
        return;
    }
    if (data_ov004_02293938 == 0) {
        if (func_ov004_021e80e4() == 0) {
            return;
        }
    }
    func_ov004_021e2ddc();
    func_ov004_021fed98(0);
    if (data_ov004_02293938 == 0) {
        func_ov004_021e35dc();
        func_ov004_021ff5d4(1, 1);
    }
    func_ov004_021ff5d4(0, 0x15);
    if (data_ov004_02293938 == 0) {
        func_ov004_021e7730(0, 1);
        func_ov004_021e7744(func_ov004_021ea130);
    } else if (data_ov004_02293938 == 2) {
        func_ov004_021e7730(0, 1);
        func_ov004_021e7744(func_ov004_021eb438);
    } else {
        func_ov004_021e7730(0, 1);
        func_ov004_021e7744(func_ov004_021eb82c);
    }
}
