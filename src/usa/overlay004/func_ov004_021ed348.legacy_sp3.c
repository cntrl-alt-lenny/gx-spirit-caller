#include "ov004_wifi.h"

extern u16 data_ov004_02293950;

void func_ov004_021ed348(void) {
    int remainder;

    if (data_ov004_02293954->scrollTask != 0) {
        return;
    }
    if (data_ov004_02293954->delay != 0) {
        data_ov004_02293954->delay--;
    }

    switch (func_ov004_021f768c()) {
    case 1:
        data_ov004_02293954->disabled = 1;
        func_ov004_021e340c();
        break;
    case 2:
        if (data_ov004_02293954->delay == 0) {
            func_ov004_021e39a4();
            data_ov004_02293950 = func_0208bcf8(func_ov004_021f76a0() * data_ov004_02293954->maxScroll,
                                               data_ov004_02293954->count);
            func_ov004_021ece90();
            data_ov004_02293954->delay = 4;
        }
        break;
    case 3:
        data_ov004_02293954->disabled = 0;
        func_ov004_021e3424();
        data_ov004_02293950 = func_0208bcf8(func_ov004_021f76a0() * data_ov004_02293954->maxScroll,
                                           data_ov004_02293954->count);
        func_ov004_021f8988(0x13);
        func_ov004_021ece90();
        remainder = func_0208bca0(data_ov004_02293950, 0x1c);
        if (remainder == 0) {
            func_ov004_021ec984();
        } else if (remainder < 0xe) {
            data_ov004_02293954->scrollTask = func_ov004_02200900(0, func_ov004_021ecaf0, 0, 0x78);
        } else {
            data_ov004_02293954->scrollTask = func_ov004_02200900(0, func_ov004_021eca50, 0, 0x78);
        }
        break;
    case 4:
        if (data_ov004_02293950 == 0) {
            if (data_ov004_02293954->scrollRefused == 0) {
                func_ov004_021f8988(9);
                data_ov004_02293954->scrollRefused = 1;
            }
        } else {
            func_ov004_021f8988(0x13);
            data_ov004_02293954->scrollTask = func_ov004_02200900(0, func_ov004_021ecaf0, 0, 0x78);
        }
        break;
    case 6:
        if (data_ov004_02293954->visibleCount <= 4U || data_ov004_02293950 == data_ov004_02293954->maxScroll) {
            if (data_ov004_02293954->scrollRefused == 0) {
                func_ov004_021f8988(9);
                data_ov004_02293954->scrollRefused = 1;
            }
        } else {
            func_ov004_021f8988(0x13);
            data_ov004_02293954->scrollTask = func_ov004_02200900(0, func_ov004_021eca50, 0, 0x78);
        }
        break;
    case 5:
    case 7:
        data_ov004_02293954->scrollRefused = 0;
        break;
    }
}
