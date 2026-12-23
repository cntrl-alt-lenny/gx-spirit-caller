#include "ov004_wifi.h"

extern const UiPoint data_ov004_022092e8;
extern const UiPoint data_ov004_022092f0;
extern const UiPoint data_ov004_022092f4;
extern const UiPoint data_ov004_02209318[];
extern const UiPoint data_ov004_02209320[];
extern const UiPoint data_ov004_02209350[];

void func_ov004_021e69a8(void) {
    UiRect rect;
    int i;

    if (func_ov004_021ffcbc(&data_ov004_02209a50) != 0) {
        for (i = 0; i < 10; i++) {
            func_ov004_021ff510(&data_ov004_02209350[i], &data_ov004_022092e8, &rect);
            if (func_ov004_021ffcbc(&rect) != 0) {
                if (data_ov004_02293b20->touched == i) {
                    func_ov004_021e695c(i);
                    goto resetHold;
                }
                goto clearSelection;
            }
        }

        for (i = 0; i < 2; i++) {
            func_ov004_021ff510(&data_ov004_02209318[i], &data_ov004_022092f0, &rect);
            if (func_ov004_021ffcbc(&rect) != 0) {
                if (data_ov004_02293b20->touched == i + 10) {
                    func_ov004_021e695c(i + 10);
                    if (i == 0) {
                        data_ov004_02293b20->heldFrames++;
                        if (data_ov004_02293b20->heldFrames >= 40) {
                            if (data_ov004_02293b20->canDelete == 0) {
                                func_ov004_021f8be8(9);
                                data_ov004_02293b20->touched = -1;
                            } else {
                                data_ov004_02293b20->typed = 16;
                                data_ov004_02293b20->heldFrames -= 7;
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
            func_ov004_021ff510(&data_ov004_02209320[i], &data_ov004_022092f4, &rect);
            if (func_ov004_021ffcbc(&rect) != 0) {
                if (data_ov004_02293b20->touched == i + 12) {
                    func_ov004_021e695c(i + 12);
                    goto resetHold;
                }
                goto clearSelection;
            }
        }
    }

clearSelection:
    func_ov004_021e695c(-1);
resetHold:
    data_ov004_02293b20->heldFrames = 0;
}
