/* func_ov004_021e8a00: touch and key input for a two-button screen. A touch
 * on either button selects it and redraws the cursor frame; otherwise A
 * confirms, B cancels, and the d-pad moves the selection. */

#include "ov004_wifi.h"

extern const UiRect data_ov004_02209198[2];
/* The members by their own symbols: check_references.py refuses base + offset. */
extern const UiRectColumn data_ov004_022091a8[];
extern const UiRectColumn data_ov004_022091aa[];
extern const UiRectColumn data_ov004_022091ac[];
extern const UiRectColumn data_ov004_022091ae[];
extern u8 data_ov004_02293900;

void func_ov004_021e8a00(void) {
    unsigned int i;

    for (i = 0; i < 2; i++) {
        if (func_ov004_021ff9f0(&data_ov004_02209198[i])) {
            func_ov004_021e347c(1);
            data_ov004_02293900 = i;
            func_ov004_021e39e4(data_ov004_022091a8[data_ov004_02293900][0],
                                data_ov004_022091ac[data_ov004_02293900][0],
                                data_ov004_022091aa[data_ov004_02293900][0],
                                data_ov004_022091ae[data_ov004_02293900][0]);
            return;
        }
    }

    if (func_ov004_021ffb10(1)) {
        func_ov004_021e347c(1);
        return;
    }
    if (func_ov004_021ffb10(2)) {
        func_ov004_021e347c(0);
        return;
    }
    if (func_ov004_021ffaec(0x40)) {
        func_ov004_021e87d4(1);
        return;
    }
    if (func_ov004_021ffaec(0x80)) {
        func_ov004_021e87d4(3);
        return;
    }
    if (func_ov004_021ffaec(0x20)) {
        func_ov004_021e87d4(0);
        return;
    }
    if (func_ov004_021ffaec(0x10)) {
        func_ov004_021e87d4(2);
    }
}
