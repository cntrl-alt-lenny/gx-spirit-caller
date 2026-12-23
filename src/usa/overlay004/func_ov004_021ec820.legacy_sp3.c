#include "ov004_wifi.h"

extern u8 data_ov004_0229394c;
extern u16 data_ov004_02293950;

void func_ov004_021ec820(int direction) {
    int moved = 1;

    switch (data_ov004_0229394c) {
    case 0:
        if (direction == 1) {
            if (data_ov004_02293950 == 0) {
                data_ov004_0229394c = 4;
            } else {
                func_ov004_021f8988(0x13);
                data_ov004_02293954->scrollTask = func_ov004_02200900(0, func_ov004_021ecaf0, 0, 0x78);
                return;
            }
        } else if (data_ov004_02293954->visibleCount > 1) {
            data_ov004_0229394c++;
        } else {
            moved = 0;
        }
        break;
    case 1:
    case 2:
        if (direction == 1) {
            data_ov004_0229394c--;
        } else if (data_ov004_02293954->visibleCount > data_ov004_0229394c + 1) {
            data_ov004_0229394c++;
        } else {
            moved = 0;
        }
        break;
    case 3:
        if (direction == 1) {
            data_ov004_0229394c--;
        } else {
            func_ov004_021ec6f8();
            return;
        }
        break;
    case 4:
        if (direction == 1) {
            moved = 0;
        } else {
            data_ov004_02293950 = 0;
            data_ov004_0229394c = 0;
            func_ov004_021ece90();
            func_ov004_021f7680(0);
        }
        break;
    }

    if (moved == 0) {
        if (data_ov004_02293954->refused == 0) {
            func_ov004_021f8988(9);
            data_ov004_02293954->refused = 1;
        }
    } else {
        func_ov004_021f8988(8);
        func_ov004_021ec984();
    }
}
