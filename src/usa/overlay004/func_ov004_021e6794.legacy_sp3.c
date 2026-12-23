#include "ov004_wifi.h"

extern const UiPoint data_ov004_02209088;
extern const UiPoint data_ov004_02209090;
extern const UiPoint data_ov004_02209094;
extern const UiPoint data_ov004_022090b8[];
extern const UiPoint data_ov004_022090c0[];
extern const UiPoint data_ov004_022090f0[];

void func_ov004_021e6794(void) {
    UiRect rect;
    int i;

    if (func_ov004_021ffa5c(&data_ov004_022097f0) != 0) {
        for (i = 0; i < 10; i++) {
            func_ov004_021ff2b0(&data_ov004_022090f0[i], &data_ov004_02209088, &rect);
            if (func_ov004_021ffa5c(&rect) != 0) {
                if (data_ov004_022938c0->touched == i) {
                    func_ov004_021e6748(i);
                    goto resetHold;
                }
                goto clearSelection;
            }
        }

        for (i = 0; i < 2; i++) {
            func_ov004_021ff2b0(&data_ov004_022090b8[i], &data_ov004_02209090, &rect);
            if (func_ov004_021ffa5c(&rect) != 0) {
                if (data_ov004_022938c0->touched == i + 10) {
                    func_ov004_021e6748(i + 10);
                    if (i == 0) {
                        data_ov004_022938c0->heldFrames++;
                        if (data_ov004_022938c0->heldFrames >= 40) {
                            if (data_ov004_022938c0->canDelete == 0) {
                                func_ov004_021f8988(9);
                                data_ov004_022938c0->touched = -1;
                            } else {
                                data_ov004_022938c0->typed = 16;
                                data_ov004_022938c0->heldFrames -= 7;
                            }
                        }
                        return;
                    }
                    goto resetHold;
                }
                goto clearSelection;
            }
        }

        for (i = 0; i < 2; i++) {
            func_ov004_021ff2b0(&data_ov004_022090c0[i], &data_ov004_02209094, &rect);
            if (func_ov004_021ffa5c(&rect) != 0) {
                if (data_ov004_022938c0->touched == i + 12) {
                    func_ov004_021e6748(i + 12);
                    goto resetHold;
                }
                goto clearSelection;
            }
        }
    }

clearSelection:
    func_ov004_021e6748(-1);
resetHold:
    data_ov004_022938c0->heldFrames = 0;
}
