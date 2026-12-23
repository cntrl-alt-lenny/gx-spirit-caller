#include "ov004_wifi.h"

extern const Point data_ov004_022092e8;
extern const Point data_ov004_022092f0;
extern const Point data_ov004_022092f4;
extern const Point data_ov004_02209318[];
extern const Point data_ov004_02209320[];
extern const Point data_ov004_02209350[];
extern const Rect data_ov004_02209a50;

void func_ov004_021e6d68(void) {
    Rect rect;
    int i;

    if (func_ov004_021ffc50(&data_ov004_02209a50) == 0) {
        return;
    }

    data_ov004_02293b20->touched = -1;
    for (i = 0; i < 10; i++) {
        func_ov004_021ff510(&data_ov004_02209350[i], &data_ov004_022092e8, &rect);
        if (func_ov004_021ffc50(&rect) != 0) {
            if (data_ov004_02293b20->canType == 0) {
                func_ov004_021f8be8(9);
                return;
            }
            func_ov004_021f8be8(0);
            data_ov004_02293b20->touched = i;
            return;
        }
    }

    for (i = 0; i < 2; i++) {
        func_ov004_021ff510(&data_ov004_02209318[i], &data_ov004_022092f0, &rect);
        if (func_ov004_021ffc50(&rect) != 0) {
            if ((i == 0 && data_ov004_02293b20->canDelete == 0) ||
                (i == 1 && data_ov004_02293b20->canConfirm == 0)) {
                func_ov004_021f8be8(9);
                return;
            }
            func_ov004_021f8be8(0);
            data_ov004_02293b20->touched = i + 10;
            return;
        }
    }

    for (i = 0; i < 2; i++) {
        func_ov004_021ff510(&data_ov004_02209320[i], &data_ov004_022092f4, &rect);
        if (func_ov004_021ffc50(&rect) != 0) {
            func_ov004_021f8be8(0);
            data_ov004_02293b20->touched = i + 12;
            return;
        }
    }
}
