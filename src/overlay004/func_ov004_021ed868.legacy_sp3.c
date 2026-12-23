#include "ov004_wifi.h"

extern const UiRect data_ov004_022094f0[5];
extern u8 data_ov004_02293bac;

void func_ov004_021ed868(void) {
    int i;

    if (data_ov004_02293bb4->scrollTask != 0) {
        return;
    }
    if (data_ov004_02293bb4->disabled != 0) {
        return;
    }

    if (func_ov004_021ffc50(&data_ov004_02209a50) != 0) {
        data_ov004_02293bb4->pressed = -1;
        for (i = 0; i < 5U; i++) {
            if (func_ov004_021ffc50(&data_ov004_022094f0[i]) != 0) {
                if (i < 4) {
                    data_ov004_02293bb4->pressed = i;
                    break;
                }
                func_ov004_021e3690(1);
                data_ov004_02293bac = i;
                func_ov004_021ecbe4();
                return;
            }
        }
    }

    if (func_ov004_021ffb78(&data_ov004_02209a50) != 0) {
        for (i = 0; i < 4; i++) {
            if (func_ov004_021ffb78(&data_ov004_022094f0[i]) != 0) {
                if (data_ov004_02293bb4->pressed != i) {
                    break;
                }
                if (i >= data_ov004_02293bb4->visibleCount) {
                    func_ov004_021f8be8(9);
                    break;
                }
                func_ov004_021e3690(1);
                data_ov004_02293bac = i;
                func_ov004_021ecbe4();
                return;
            }
        }
    }

    if (func_ov004_021ffd70(1) != 0) {
        func_ov004_021e3690(1);
        func_ov004_021f78b0();
        return;
    }
    if (func_ov004_021ffd70(2) != 0) {
        func_ov004_021e3690(0);
        return;
    }
    if (func_ov004_021ffd4c(0x200) != 0) {
        func_ov004_021ec958();
        return;
    }
    if (func_ov004_021ffd28(0x200) != 0) {
        data_ov004_02293bb4->refused = 0;
        return;
    }
    if (func_ov004_021ffd4c(0x100) != 0) {
        func_ov004_021ec9f4();
        return;
    }
    if (func_ov004_021ffd28(0x100) != 0) {
        data_ov004_02293bb4->refused = 0;
        return;
    }
    if (func_ov004_021ffd4c(0x40) != 0) {
        func_ov004_021eca80(1);
        return;
    }
    if (func_ov004_021ffd28(0x40) != 0) {
        data_ov004_02293bb4->refused = 0;
        return;
    }
    if (func_ov004_021ffd4c(0x80) != 0) {
        func_ov004_021eca80(3);
        return;
    }
    if (func_ov004_021ffd28(0x80) != 0) {
        data_ov004_02293bb4->refused = 0;
    }
}
