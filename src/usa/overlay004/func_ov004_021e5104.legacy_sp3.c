/* func_ov004_021e5104: stylus release on the on-screen keyboard. The key under
 * the stylus is pressed only if it is the one first touched. */

#include "ov004_wifi.h"

extern const u8 data_ov004_02208db0[];
extern const u8 data_ov004_02208ddc[];
extern const UiPoint data_ov004_02208df0;
extern const UiPoint data_ov004_02208e00;
extern const u8 *const data_ov004_0220a3f4[];

void func_ov004_021e5104(void) {
    UiRect rect;
    const UiPoint *size;
    const UiPoint *pos;
    int i;

    data_ov004_022938bc->typed = 0;
    if (!func_ov004_021ff918(&data_ov004_022097f0)) {
        return;
    }

    for (i = 0; i < 47; i++) {
        func_ov004_021ff2b0(&data_ov004_02208e0c[i], &data_ov004_02208dc0, &rect);
        if (func_ov004_021ff918(&rect)) {
            if (data_ov004_022938bc->touchedKey != i) {
                return;
            }
            data_ov004_022938bc->typed =
                data_ov004_0220a3f4[data_ov004_022938bc->layout][i];
            if (data_ov004_022938bc->layout == 1) {
                func_ov004_021e48d8(0);
            }
            data_ov004_022938bc->selectedKey = i;
            func_ov004_021e4720();
            return;
        }
    }

    /* The first two of the four wide keys switch the page and come last. */
    size = data_ov004_02208e04;
    pos = data_ov004_02208df4;
    for (i = 2; i < 4; i++, size++, pos++) {
        func_ov004_021ff2b0(pos, size, &rect);
        if (func_ov004_021ff918(&rect)) {
            if (data_ov004_022938bc->touchedKey != i + 47) {
                return;
            }
            data_ov004_022938bc->typed = data_ov004_02208ddc[i];
            if (data_ov004_022938bc->layout == 1) {
                func_ov004_021e48d8(0);
            }
            data_ov004_022938bc->selectedKey = i + 47;
            func_ov004_021e4720();
            return;
        }
    }

    for (i = 0; i < 2; i++) {
        func_ov004_021ff2b0(&data_ov004_02208de4[i], &data_ov004_02208dbc, &rect);
        if (func_ov004_021ff918(&rect)) {
            if (data_ov004_022938bc->touchedKey != i + 51) {
                return;
            }
            data_ov004_022938bc->typed = data_ov004_02208db0[i];
            data_ov004_022938bc->selectedKey = i + 51;
            func_ov004_021e4720();
            return;
        }
    }

    func_ov004_021ff2b0(&data_ov004_02208dec[0], &data_ov004_02208dfc[0], &rect);
    if (func_ov004_021ff918(&rect)) {
        if (data_ov004_022938bc->touchedKey != 47) {
            return;
        }
        func_ov004_021e50cc();
        data_ov004_022938bc->selectedKey = 47;
        func_ov004_021e4720();
        return;
    }

    func_ov004_021ff2b0(&data_ov004_02208df0, &data_ov004_02208e00, &rect);
    if (func_ov004_021ff918(&rect)) {
        if (data_ov004_022938bc->touchedKey != 48) {
            return;
        }
        func_ov004_021e5094();
        data_ov004_022938bc->selectedKey = 48;
        func_ov004_021e4720();
    }
}
