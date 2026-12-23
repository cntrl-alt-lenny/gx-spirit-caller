#pragma thumb on
#include "ov004_warp.h"
/* Shuts the driver down and gives its memory back. */
int func_ov004_021e2490(void) {
    int running = 1;
    int message;
    if (func_ov004_021e2890() != 0) {
        do {
            func_02091768(10);
            while ((message = func_ov004_021e2600()) != 0) {
                switch (message) {
                case 4:
                case 5:
                    break;
                case 20:
                    running = 0;
                    break;
                default:
                    running = 0;
                    break;
                }
            }
        } while (running);
    }
    if (data_ov004_022925e4 != 0) {
        data_ov004_0229259c(data_ov004_022925e4);
        data_ov004_022925e4 = 0;
    }
    return 1;
}
