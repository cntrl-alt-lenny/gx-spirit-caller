#include "ov004_wifi.h"

extern u8 data_ov004_0229390c;
extern u8 data_ov004_02293910;
extern void *data_ov004_02293914;
extern UiOam *data_ov004_02293918;

void func_ov004_021e9b04(void) {
    if (func_ov004_021feac4(1) != 0) {
        return;
    }
    if (func_ov004_021feac4(0) != 0) {
        return;
    }
    if (func_ov004_021e343c() == 0) {
        return;
    }

    func_ov004_022000b0(data_ov004_02293918);
    func_ov004_021e39a4();
    func_ov004_021e35dc();
    func_ov004_021fdad8(data_ov004_02293914);
    func_ov004_021ff5d4(1, 1);
    func_ov004_021ff5d4(0, 0x14);

    if (data_ov004_02293910 == 0) {
        func_ov004_021e7730(0, 0);
        func_ov004_021e7744(func_ov004_021e8d3c);
        return;
    }
    switch (data_ov004_0229390c) {
    case 0:
        func_ov004_021e7730(0, 1);
        func_ov004_021e7744(func_ov004_021e99f4);
        break;
    case 1:
        func_ov004_021e7730(0, 1);
        func_ov004_021e7744(func_ov004_021e920c);
        break;
    case 2:
        func_ov004_021e7730(0, 1);
        func_ov004_021e7744(func_ov004_021eadd8);
        break;
    }
}
