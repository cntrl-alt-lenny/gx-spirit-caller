#include "ov004_wifi.h"

extern UiRect data_ov004_02209734[];

void func_ov004_021f4c5c(void) {
    unsigned int i;

    for (i = 0; i < 7; i++) {
        if (func_ov004_021ffc50(&data_ov004_02209734[i])) {
            func_ov004_021e3690(1);
            data_ov004_02293bf0 = i;
            func_ov004_021f47f8();
            return;
        }
    }

    if (func_ov004_021ffd70(1)) {
        func_ov004_021e3690(1);
    } else if (func_ov004_021ffd70(2)) {
        func_ov004_021e3690(0);
    } else if (func_ov004_021ffd4c(0x40)) {
        func_ov004_021f45d8(1);
    } else if (func_ov004_021ffd4c(0x80)) {
        func_ov004_021f45d8(3);
    } else if (func_ov004_021ffd4c(0x20)) {
        func_ov004_021f45d8(0);
    } else if (func_ov004_021ffd4c(0x10)) {
        func_ov004_021f45d8(2);
    }
}
