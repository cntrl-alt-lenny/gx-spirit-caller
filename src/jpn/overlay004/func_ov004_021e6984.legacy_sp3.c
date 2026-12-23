/* func_ov004_021e6984: stylus release on the on-screen number pad. The key
 * under the stylus is pressed only if it is the one first touched. */

#include "ov004_wifi.h"

extern const u8 data_ov004_02209080[];
extern const u8 data_ov004_02209084[];
extern const UiPoint data_ov004_02209088;
extern const UiPoint data_ov004_02209090;
extern const UiPoint data_ov004_02209094;
extern const UiPoint data_ov004_022090b8[];
extern const UiPoint data_ov004_022090c0[];
extern const u8 data_ov004_022090c8[];
extern const UiPoint data_ov004_022090f0[];

void func_ov004_021e6984(void) {
    UiRect rect;
    int i;

    data_ov004_022938c0->typed = 0;
    if (!func_ov004_021ff918(&data_ov004_022097f0)) {
        return;
    }

    for (i = 0; i < 10; i++) {
        func_ov004_021ff2b0(&data_ov004_022090f0[i], &data_ov004_02209088, &rect);
        if (func_ov004_021ff918(&rect)) {
            if (data_ov004_022938c0->touched != i) {
                return;
            }
            data_ov004_022938c0->typed = data_ov004_022090c8[i];
            data_ov004_022938c0->cursor = i;
            func_ov004_021e618c();
            return;
        }
    }

    for (i = 0; i < 2; i++) {
        func_ov004_021ff2b0(&data_ov004_022090b8[i], &data_ov004_02209090, &rect);
        if (func_ov004_021ff918(&rect)) {
            if (data_ov004_022938c0->touched != i + 10) {
                return;
            }
            data_ov004_022938c0->typed = data_ov004_02209084[i];
            data_ov004_022938c0->cursor = i + 10;
            func_ov004_021e618c();
            return;
        }
    }

    for (i = 0; i < 2; i++) {
        func_ov004_021ff2b0(&data_ov004_022090c0[i], &data_ov004_02209094, &rect);
        if (func_ov004_021ff918(&rect)) {
            if (data_ov004_022938c0->touched != i + 12) {
                return;
            }
            data_ov004_022938c0->typed = data_ov004_02209080[i];
            data_ov004_022938c0->cursor = i + 12;
            func_ov004_021e618c();
            return;
        }
    }
}
