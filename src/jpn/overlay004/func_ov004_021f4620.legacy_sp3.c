#include "ov004_wifi.h"

extern const char data_ov004_0220ac88[];

void func_ov004_021f4620(void) {
    u32 i;

    if (func_ov004_021feac4(1) != 0) {
        return;
    }
    if (func_ov004_021feac4(0) != 0) {
        return;
    }
    if (func_ov004_021f8b10() == 0) {
        return;
    }
    if (func_ov004_021e343c() == 0) {
        return;
    }

    for (i = 0; i < 3; i++) {
        if (data_ov004_02293994->slots[i]) {
            func_ov004_021fe224(data_ov004_02293994->slots[i]);
        }
    }
    for (i = 0; i < 3; i++) {
        if (data_ov004_02293994->eraseButtons[i]) {
            func_ov004_021fe224(data_ov004_02293994->eraseButtons[i]);
        }
    }

    func_ov004_021e39a4();
    func_ov004_021e35dc();
    func_ov004_021fdad8(data_ov004_02293994->background);
    func_ov004_021e38fc(data_ov004_0220ac88, GX_LoadOBJPltt);
    func_ov004_021ff5d4(1, 1);
    func_ov004_021ff5d4(0, 0x14);

    if (data_ov004_02293994->outcome == 2) {
        func_ov004_021e7730(0, 0);
        func_ov004_021e7744(func_ov004_021e8d3c);
    } else {
        switch (data_ov004_02293990) {
        case 0:
        case 1:
        case 2:
            func_ov004_021e7730(2, 0);
            if (func_ov004_021f88a0()->data.status == 0xff) {
                func_ov004_021e7744(func_ov004_021f5600);
            } else {
                func_ov004_021e76f4(0, 0);
                func_ov004_021eff30(0);
                func_ov004_021e7744(func_ov004_021f2488);
            }
            break;
        case 3:
            func_ov004_021e7730(2, 1);
            func_ov004_021e7744(func_ov004_021f6758);
            break;
        }
    }
    func_ov004_021ff6cc(&data_ov004_02293994);
}
