/* func_ov004_021e8c14: touch and key input for a two-button screen. A touch
 * on either button selects it and redraws the cursor frame; otherwise A
 * confirms, B cancels, and the d-pad moves the selection. */

#include "ov004_wifi.h"

extern const UiRect data_ov004_022093f8[2];
/* The members by their own symbols: check_references.py refuses base + offset. */
extern const UiRectColumn data_ov004_02209408[];
extern const UiRectColumn data_ov004_0220940a[];
extern const UiRectColumn data_ov004_0220940c[];
extern const UiRectColumn data_ov004_0220940e[];
extern u8 data_ov004_02293b60;

void func_ov004_021e8c14(void) {
    unsigned int i;

    for (i = 0; i < 2; i++) {
        if (func_ov004_021ffc50(&data_ov004_022093f8[i])) {
            func_ov004_021e3690(1);
            data_ov004_02293b60 = i;
            func_ov004_021e3bf8(data_ov004_02209408[data_ov004_02293b60][0],
                                data_ov004_0220940c[data_ov004_02293b60][0],
                                data_ov004_0220940a[data_ov004_02293b60][0],
                                data_ov004_0220940e[data_ov004_02293b60][0]);
            return;
        }
    }

    if (func_ov004_021ffd70(1)) {
        func_ov004_021e3690(1);
        return;
    }
    if (func_ov004_021ffd70(2)) {
        func_ov004_021e3690(0);
        return;
    }
    if (func_ov004_021ffd4c(0x40)) {
        func_ov004_021e89e8(1);
        return;
    }
    if (func_ov004_021ffd4c(0x80)) {
        func_ov004_021e89e8(3);
        return;
    }
    if (func_ov004_021ffd4c(0x20)) {
        func_ov004_021e89e8(0);
        return;
    }
    if (func_ov004_021ffd4c(0x10)) {
        func_ov004_021e89e8(2);
    }
}
