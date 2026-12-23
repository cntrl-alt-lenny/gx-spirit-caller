/* func_ov004_021e53ec: stylus press on the on-screen keyboard. Remembers which
 * key was touched first, or -1; keys that are switched off only make the error
 * sound. */

#include "ov004_wifi.h"

extern const int data_ov004_0220a40c[];

void func_ov004_021e53ec(void) {
    UiRect rect;
    int i;

    if (!func_ov004_021ff9f0(&data_ov004_022097f0)) {
        return;
    }
    data_ov004_022938bc->touchedKey = -1;

    for (i = 0; i < 47; i++) {
        func_ov004_021ff2b0(&data_ov004_02208e0c[i], &data_ov004_02208dc0, &rect);
        if (func_ov004_021ff9f0(&rect)) {
            if (!data_ov004_022938bc->canType) {
                func_ov004_021f8988(9);
                return;
            }
            func_ov004_021f8988(0);
            data_ov004_022938bc->touchedKey = i;
            return;
        }
    }

    for (i = 0; i < 4; i++) {
        func_ov004_021ff2b0(&data_ov004_02208dec[i], &data_ov004_02208dfc[i], &rect);
        if (func_ov004_021ff9f0(&rect)) {
            if ((i == 3 && !data_ov004_022938bc->canDelete) ||
                (i == 2 && !data_ov004_022938bc->canType)) {
                func_ov004_021f8988(9);
                return;
            }
            func_ov004_021f8988(data_ov004_0220a40c[i]);
            data_ov004_022938bc->touchedKey = i + 47;
            return;
        }
    }

    for (i = 0; i < 2; i++) {
        func_ov004_021ff2b0(&data_ov004_02208de4[i], &data_ov004_02208dbc, &rect);
        if (func_ov004_021ff9f0(&rect)) {
            func_ov004_021f8988(0);
            data_ov004_022938bc->touchedKey = i + 51;
            return;
        }
    }
}
