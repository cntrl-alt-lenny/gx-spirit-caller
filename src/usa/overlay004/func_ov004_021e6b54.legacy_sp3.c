#include "ov004_wifi.h"

extern const UiPoint data_ov004_02209088;
extern const UiPoint data_ov004_02209090;
extern const UiPoint data_ov004_02209094;
extern const UiPoint data_ov004_022090b8[];
extern const UiPoint data_ov004_022090c0[];
extern const UiPoint data_ov004_022090f0[];

void func_ov004_021e6b54(void) {
    UiRect rect;
    int i;

    if (func_ov004_021ff9f0(&data_ov004_022097f0) == 0) {
        return;
    }

    data_ov004_022938c0->touched = -1;
    for (i = 0; i < 10; i++) {
        func_ov004_021ff2b0(&data_ov004_022090f0[i], &data_ov004_02209088, &rect);
        if (func_ov004_021ff9f0(&rect) != 0) {
            if (data_ov004_022938c0->canType == 0) {
                func_ov004_021f8988(9);
                return;
            }
            func_ov004_021f8988(0);
            data_ov004_022938c0->touched = i;
            return;
        }
    }

    for (i = 0; i < 2; i++) {
        func_ov004_021ff2b0(&data_ov004_022090b8[i], &data_ov004_02209090, &rect);
        if (func_ov004_021ff9f0(&rect) != 0) {
            if ((i == 0 && data_ov004_022938c0->canDelete == 0) ||
                (i == 1 && data_ov004_022938c0->canConfirm == 0)) {
                func_ov004_021f8988(9);
                return;
            }
            func_ov004_021f8988(0);
            data_ov004_022938c0->touched = i + 10;
            return;
        }
    }

    for (i = 0; i < 2; i++) {
        func_ov004_021ff2b0(&data_ov004_022090c0[i], &data_ov004_02209094, &rect);
        if (func_ov004_021ff9f0(&rect) != 0) {
            func_ov004_021f8988(0);
            data_ov004_022938c0->touched = i + 12;
            return;
        }
    }
}
