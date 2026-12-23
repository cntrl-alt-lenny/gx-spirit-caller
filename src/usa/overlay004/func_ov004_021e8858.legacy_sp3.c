#include "ov004_wifi.h"

extern u8 data_ov004_02293900;
extern void *data_ov004_02293904;

void func_ov004_021e8858(void) {
    if (func_ov004_021feac4(1) != 0) {
        return;
    }
    if (func_ov004_021feac4(0) != 0) {
        return;
    }
    func_ov004_021e39a4();
    func_ov004_021e35dc();
    func_ov004_021fdad8(data_ov004_02293904);
    func_ov004_021ff5d4(1, 1);
    func_ov004_021ff5d4(0, 0x14);
    switch (data_ov004_02293900) {
    case 0:
        func_ov004_021e7730(1, 0);
        func_ov004_021e7744(func_ov004_021f4e50);
        break;
    case 1:
        func_ov004_021e7730(0, 0);
        func_ov004_021e7744(func_ov004_021ea130);
        break;
    }
}
