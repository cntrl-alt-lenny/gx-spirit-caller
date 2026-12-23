#pragma thumb on
#include "ov004_warp.h"
/* Stops the set-up and waits for its thread, then shuts the driver down. */
int func_ov004_021def74(void) {
    int step;
    int result;
    if (data_ov004_02292394 != 0) {
        step = data_ov004_02292368;
        data_ov004_02292340 = 1;
        while (data_ov004_02292368 >= 1 && data_ov004_02292368 <= 5) func_02091680(100);
        func_02091680(500);
        while (func_020919f8(&data_ov004_02292468) == 0) {
            func_020918f0(&data_ov004_02292468);
            func_02091a0c(&data_ov004_02292468);
        }
        if (data_ov004_02292360 != 0) {
            data_ov004_0229233c(data_ov004_02292360);
            data_ov004_02292360 = 0;
        }
        data_ov004_02292394 = 0;
        if (step != data_ov004_02292368) func_ov004_021def00();
    }
    if (data_ov004_022923a4 > 0) {
        result = func_ov004_021e227c();
        data_ov004_022923a4 = 0;
        return result;
    }
    return -10;
}
