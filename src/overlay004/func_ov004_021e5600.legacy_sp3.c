/* func_ov004_021e5600: stylus press on the on-screen keyboard. Remembers which
 * key was touched first, or -1; keys that are switched off only make the error
 * sound. */

#include "ov004_wifi.h"

extern const int data_ov004_0220a66c[];

void func_ov004_021e5600(void) {
    UiRect rect;
    int i;

    if (!func_ov004_021ffc50(&data_ov004_02209a50)) {
        return;
    }
    data_ov004_02293b1c->touchedKey = -1;

    for (i = 0; i < 47; i++) {
        func_ov004_021ff510(&data_ov004_0220906c[i], &data_ov004_02209020, &rect);
        if (func_ov004_021ffc50(&rect)) {
            if (!data_ov004_02293b1c->canType) {
                func_ov004_021f8be8(9);
                return;
            }
            func_ov004_021f8be8(0);
            data_ov004_02293b1c->touchedKey = i;
            return;
        }
    }

    for (i = 0; i < 4; i++) {
        func_ov004_021ff510(&data_ov004_0220904c[i], &data_ov004_0220905c[i], &rect);
        if (func_ov004_021ffc50(&rect)) {
            if ((i == 3 && !data_ov004_02293b1c->canDelete) ||
                (i == 2 && !data_ov004_02293b1c->canType)) {
                func_ov004_021f8be8(9);
                return;
            }
            func_ov004_021f8be8(data_ov004_0220a66c[i]);
            data_ov004_02293b1c->touchedKey = i + 47;
            return;
        }
    }

    for (i = 0; i < 2; i++) {
        func_ov004_021ff510(&data_ov004_02209044[i], &data_ov004_0220901c, &rect);
        if (func_ov004_021ffc50(&rect)) {
            func_ov004_021f8be8(0);
            data_ov004_02293b1c->touchedKey = i + 51;
            return;
        }
    }
}
