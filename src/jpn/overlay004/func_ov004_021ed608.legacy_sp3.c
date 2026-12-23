#include "ov004_wifi.h"

extern const UiRect data_ov004_02209290[5];
extern u8 data_ov004_0229394c;

void func_ov004_021ed608(void) {
    int i;

    if (data_ov004_02293954->scrollTask != 0) {
        return;
    }
    if (data_ov004_02293954->disabled != 0) {
        return;
    }

    if (func_ov004_021ff9f0(&data_ov004_022097f0) != 0) {
        data_ov004_02293954->pressed = -1;
        for (i = 0; i < 5U; i++) {
            if (func_ov004_021ff9f0(&data_ov004_02209290[i]) != 0) {
                if (i < 4) {
                    data_ov004_02293954->pressed = i;
                    break;
                }
                func_ov004_021e347c(1);
                data_ov004_0229394c = i;
                func_ov004_021ec984();
                return;
            }
        }
    }

    if (func_ov004_021ff918(&data_ov004_022097f0) != 0) {
        for (i = 0; i < 4; i++) {
            if (func_ov004_021ff918(&data_ov004_02209290[i]) != 0) {
                if (data_ov004_02293954->pressed != i) {
                    break;
                }
                if (i >= data_ov004_02293954->visibleCount) {
                    func_ov004_021f8988(9);
                    break;
                }
                func_ov004_021e347c(1);
                data_ov004_0229394c = i;
                func_ov004_021ec984();
                return;
            }
        }
    }

    if (func_ov004_021ffb10(1) != 0) {
        func_ov004_021e347c(1);
        func_ov004_021f7650();
        return;
    }
    if (func_ov004_021ffb10(2) != 0) {
        func_ov004_021e347c(0);
        return;
    }
    if (func_ov004_021ffaec(0x200) != 0) {
        func_ov004_021ec6f8();
        return;
    }
    if (func_ov004_021ffac8(0x200) != 0) {
        data_ov004_02293954->refused = 0;
        return;
    }
    if (func_ov004_021ffaec(0x100) != 0) {
        func_ov004_021ec794();
        return;
    }
    if (func_ov004_021ffac8(0x100) != 0) {
        data_ov004_02293954->refused = 0;
        return;
    }
    if (func_ov004_021ffaec(0x40) != 0) {
        func_ov004_021ec820(1);
        return;
    }
    if (func_ov004_021ffac8(0x40) != 0) {
        data_ov004_02293954->refused = 0;
        return;
    }
    if (func_ov004_021ffaec(0x80) != 0) {
        func_ov004_021ec820(3);
        return;
    }
    if (func_ov004_021ffac8(0x80) != 0) {
        data_ov004_02293954->refused = 0;
    }
}
