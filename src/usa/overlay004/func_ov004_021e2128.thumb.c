#pragma thumb on
#include "ov004_warp.h"
/* Joins the network found and starts the sockets. Returns 1, or the error below 0. */
int func_ov004_021e2128(void) {
    int running = 1;
    int result = -2;
    int message;
    OSAlarm alarm;
    WMBssDesc *desc = &data_ov004_0229238c[data_ov004_02292348];
    if (desc == 0) return 0;
    if (func_ov004_021e25cc(desc, 0, 0x30000) == 0) return -2;
    func_02093524(&alarm);
    func_0209336c(&alarm, MS_TO_TICKS(8000), func_ov004_021e23a4, (void *)18);
    do {
        if (func_ov004_021df218() >= data_ov004_0220a0e8) {
            result = -3;
            break;
        }
        if (data_ov004_02292340 != 0) {
            result = -8;
            break;
        }
        func_02091680(10);
        while ((message = func_ov004_021e23ec()) != 0) {
            switch (message) {
            case 4:
            case 5:
            case 18:
            case 19:
                break;
            case 12:
                running = 0;
                result = 1;
                break;
            case 13:
                if (data_ov004_02292340 != 0) {
                    running = 0;
                    result = -8;
                } else if (func_ov004_021e25cc(desc, 0, 0x30000) == 0) {
                    return result;
                }
                break;
            default:
                running = 0;
                break;
            }
        }
    } while (running);
    func_020933bc(&alarm);
    while (func_ov004_021e23ec() != 0) {
    }
    if (result > 0) {
        data_ov004_02292350 = 1;
        if (func_0206e748(&data_ov004_0220a14c) < 0) {
            result = -2;
        } else {
            data_ov004_02292354 = 1;
        }
    }
    return result;
}
