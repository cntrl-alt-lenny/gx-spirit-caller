#pragma thumb on
#include "ov004_warp.h"
/* Joins the network found and starts the sockets. Returns 1, or the error below 0. */
int func_ov004_021e233c(void) {
    int running = 1;
    int result = -2;
    int message;
    OSAlarm alarm;
    WMBssDesc *desc = &data_ov004_022925ec[data_ov004_022925a8];
    if (desc == 0) return 0;
    if (func_ov004_021e27e0(desc, 0, 0x30000) == 0) return -2;
    func_0209360c(&alarm);
    func_02093454(&alarm, MS_TO_TICKS(8000), func_ov004_021e25b8, (void *)18);
    do {
        if (func_ov004_021df42c() >= data_ov004_0220a348) {
            result = -3;
            break;
        }
        if (data_ov004_022925a0 != 0) {
            result = -8;
            break;
        }
        func_02091768(10);
        while ((message = func_ov004_021e2600()) != 0) {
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
                if (data_ov004_022925a0 != 0) {
                    running = 0;
                    result = -8;
                } else if (func_ov004_021e27e0(desc, 0, 0x30000) == 0) {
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
    while (func_ov004_021e2600() != 0) {
    }
    if (result > 0) {
        data_ov004_022925b0 = 1;
        if (func_0206e7bc(&data_ov004_0220a3ac) < 0) {
            result = -2;
        } else {
            data_ov004_022925b4 = 1;
        }
    }
    return result;
}
