#include "ov004_wifi.h"

extern const char data_ov004_0220b048[];
extern const char data_ov004_0220b06c[];

void func_ov004_021fb6f4(void) {
    if (data_ov004_02293a08->state == 1) {
        if (data_ov004_02293a04 != 0) {
            data_ov004_02293a04(0x8000000, data_ov004_0220b048);
        }
        return;
    }
    if (data_ov004_02293a04 != 0) {
        data_ov004_02293a04(0x8000000, data_ov004_0220b06c, data_ov004_02293a08->state);
    }
    if (data_ov004_02293a08->state != 6 && data_ov004_02293a08->state != 5 &&
        data_ov004_02293a08->state != 4) {
        func_ov004_021fc9d0(3);
        func_ov004_021fb844();
        return;
    }

    func_ov004_021fc9d0(3);
    switch (data_ov004_02293a08->mode) {
    case 3:
        if (func_ov004_021fc220() == 0) {
            func_ov004_021fb844();
        }
        break;
    case 1:
    case 5:
        if (func_ov004_021fc1e4() == 0) {
            func_ov004_021fb844();
        }
        break;
    case 2:
        if (func_ov004_021fc384() == 0) {
            func_ov004_021fb844();
        }
        break;
    case 0:
    case 4:
        if (func_ov004_021fc348() == 0) {
            func_ov004_021fb844();
        }
        break;
    }
}
