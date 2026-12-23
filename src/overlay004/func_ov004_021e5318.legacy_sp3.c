/* func_ov004_021e5318: stylus release on the on-screen keyboard. The key under
 * the stylus is pressed only if it is the one first touched. */

#include "ov004_wifi.h"

extern const u8 data_ov004_02209010[];
extern const u8 data_ov004_0220903c[];
extern const UiPoint data_ov004_02209050;
extern const UiPoint data_ov004_02209060;
extern const u8 *const data_ov004_0220a654[];

void func_ov004_021e5318(void) {
    UiRect rect;
    const UiPoint *size;
    const UiPoint *pos;
    int i;

    data_ov004_02293b1c->typed = 0;
    if (!func_ov004_021ffb78(&data_ov004_02209a50)) {
        return;
    }

    for (i = 0; i < 47; i++) {
        func_ov004_021ff510(&data_ov004_0220906c[i], &data_ov004_02209020, &rect);
        if (func_ov004_021ffb78(&rect)) {
            if (data_ov004_02293b1c->touchedKey != i) {
                return;
            }
            data_ov004_02293b1c->typed =
                data_ov004_0220a654[data_ov004_02293b1c->layout][i];
            if (data_ov004_02293b1c->layout == 1) {
                func_ov004_021e4aec(0);
            }
            data_ov004_02293b1c->selectedKey = i;
            func_ov004_021e4934();
            return;
        }
    }

    /* The first two of the four wide keys switch the page and come last. */
    size = data_ov004_02209064;
    pos = data_ov004_02209054;
    for (i = 2; i < 4; i++, size++, pos++) {
        func_ov004_021ff510(pos, size, &rect);
        if (func_ov004_021ffb78(&rect)) {
            if (data_ov004_02293b1c->touchedKey != i + 47) {
                return;
            }
            data_ov004_02293b1c->typed = data_ov004_0220903c[i];
            if (data_ov004_02293b1c->layout == 1) {
                func_ov004_021e4aec(0);
            }
            data_ov004_02293b1c->selectedKey = i + 47;
            func_ov004_021e4934();
            return;
        }
    }

    for (i = 0; i < 2; i++) {
        func_ov004_021ff510(&data_ov004_02209044[i], &data_ov004_0220901c, &rect);
        if (func_ov004_021ffb78(&rect)) {
            if (data_ov004_02293b1c->touchedKey != i + 51) {
                return;
            }
            data_ov004_02293b1c->typed = data_ov004_02209010[i];
            data_ov004_02293b1c->selectedKey = i + 51;
            func_ov004_021e4934();
            return;
        }
    }

    func_ov004_021ff510(&data_ov004_0220904c[0], &data_ov004_0220905c[0], &rect);
    if (func_ov004_021ffb78(&rect)) {
        if (data_ov004_02293b1c->touchedKey != 47) {
            return;
        }
        func_ov004_021e52e0();
        data_ov004_02293b1c->selectedKey = 47;
        func_ov004_021e4934();
        return;
    }

    func_ov004_021ff510(&data_ov004_02209050, &data_ov004_02209060, &rect);
    if (func_ov004_021ffb78(&rect)) {
        if (data_ov004_02293b1c->touchedKey != 48) {
            return;
        }
        func_ov004_021e52a8();
        data_ov004_02293b1c->selectedKey = 48;
        func_ov004_021e4934();
    }
}
