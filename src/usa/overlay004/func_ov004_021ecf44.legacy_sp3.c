#include "ov004_wifi.h"

typedef UiOam UiOam;

extern u8 data_ov004_0229394c;

void func_ov004_021ecf44(void) {
    int i;

    if (func_ov004_021feac4(1) != 0) {
        return;
    }
    if (func_ov004_021feac4(0) != 0) {
        return;
    }
    if (func_ov004_021e343c() == 0) {
        return;
    }

    func_ov004_02200840(1, data_ov004_02293954->task);
    for (i = 0; i < 5; i++) {
        if (data_ov004_02293954->security[i] != 0) {
            func_ov004_022000b0(data_ov004_02293954->security[i]);
        }
        if (data_ov004_02293954->signal[i] != 0) {
            func_ov004_022000b0(data_ov004_02293954->signal[i]);
        }
    }
    func_ov004_021fedc4(data_ov004_02293954->background);
    func_ov004_021f76b4();
    func_ov004_021e39a4();
    func_ov004_021e35dc();
    func_ov004_021f7024();
    func_ov004_021fdad8(data_ov004_02293954->palette);
    func_ov004_021fdad8(data_ov004_02293954->map);
    func_ov004_021ff5d4(1, 1);
    func_ov004_021ff5d4(0, 0x1d);
    *(u32 *)0x04000010 = 0;
    *(u32 *)0x04000018 = 0;

    if (data_ov004_02293954->confirmed == 0) {
        func_ov004_021f7cac();
        func_ov004_021f8360(func_ov004_021f88a0()->slot);
        func_ov004_021e7730(2, 0);
        func_ov004_021e7744(func_ov004_021f5600);
    } else if (data_ov004_0229394c == 4) {
        func_ov004_021f7cac();
        func_ov004_021e7730(0, 1);
        func_ov004_021e7744(func_ov004_021f3fdc);
    } else {
        func_ov004_021f8840(&data_ov004_02293954->networks[data_ov004_02293954->selected]);
        func_ov004_021e7730(0, 0);
        if (data_ov004_02293954->networks[data_ov004_02293954->selected].security != 0) {
            func_ov004_021e7730(0, 1);
            func_ov004_021e76f4(1, 1);
            func_ov004_021e7744(func_ov004_021ee8cc);
        } else {
            func_ov004_021e7730(0, 1);
            func_ov004_021e76f4(0, 1);
            func_ov004_021e7744(func_ov004_021f60b8);
        }
    }
    func_ov004_021ff6cc(&data_ov004_02293954);
}
