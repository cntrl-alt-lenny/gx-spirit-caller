#include "ov004_wifi.h"

extern const char data_ov004_0220aee8[];

void func_ov004_021f4880(void) {
    u32 i;

    if (func_ov004_021fed24(1) != 0) {
        return;
    }
    if (func_ov004_021fed24(0) != 0) {
        return;
    }
    if (func_ov004_021f8d70() == 0) {
        return;
    }
    if (func_ov004_021e3650() == 0) {
        return;
    }

    for (i = 0; i < 3; i++) {
        if (data_ov004_02293bf4->slots[i]) {
            func_ov004_021fe484(data_ov004_02293bf4->slots[i]);
        }
    }
    for (i = 0; i < 3; i++) {
        if (data_ov004_02293bf4->eraseButtons[i]) {
            func_ov004_021fe484(data_ov004_02293bf4->eraseButtons[i]);
        }
    }

    func_ov004_021e3bb8();
    func_ov004_021e37f0();
    func_ov004_021fdd38(data_ov004_02293bf4->background);
    func_ov004_021e3b10(data_ov004_0220aee8, GX_LoadOBJPltt);
    func_ov004_021ff834(1, 1);
    func_ov004_021ff834(0, 0x14);

    if (data_ov004_02293bf4->outcome == 2) {
        func_ov004_021e7944(0, 0);
        func_ov004_021e7958(func_ov004_021e8f50);
    } else {
        switch (data_ov004_02293bf0) {
        case 0:
        case 1:
        case 2:
            func_ov004_021e7944(2, 0);
            if (func_ov004_021f8b00()->data.status == 0xff) {
                func_ov004_021e7958(func_ov004_021f5860);
            } else {
                func_ov004_021e7908(0, 0);
                func_ov004_021f0190(0);
                func_ov004_021e7958(func_ov004_021f26e8);
            }
            break;
        case 3:
            func_ov004_021e7944(2, 1);
            func_ov004_021e7958(func_ov004_021f69b8);
            break;
        }
    }
    func_ov004_021ff92c(&data_ov004_02293bf4);
}
