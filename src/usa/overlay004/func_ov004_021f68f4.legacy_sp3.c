#include "ov004_wifi.h"

extern unsigned char data_ov004_022939b8;

void func_ov004_021f68f4(int mode) {
    if (data_ov004_022939b8 != 0) {
        return;
    }
    switch (mode) {
    case 0:
        data_ov004_022939b8 = 3;
        func_ov004_021f8924();
        func_ov004_021f8988(0x12);
        func_ov004_021fa638(0x10, 1, 1, -1, 0);
        func_ov004_021e340c();
        func_ov004_021e7744(func_ov004_021f68bc);
        break;
    case 1:
        data_ov004_022939b8 = 1;
        func_ov004_021f8924();
        func_ov004_021e7744(func_ov004_021f6b80);
        break;
    case 2:
        func_ov004_021f8924();
        func_ov004_021f9ae0(0);
        func_ov004_021fa638(0x11, 0, 1, -1, 0);
        func_ov004_021e340c();
        func_ov004_021e7744(func_ov004_021f6828);
        break;
    case 3:
        data_ov004_022939b8 = 2;
        func_ov004_021f8924();
        func_ov004_021f8988(9);
        func_ov004_021e7744(func_ov004_021f6b80);
        break;
    }
}
