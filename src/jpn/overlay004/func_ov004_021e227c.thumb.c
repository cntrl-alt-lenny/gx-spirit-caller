#pragma thumb on
#include "ov004_warp.h"
/* Shuts the driver down and gives its memory back. */
int func_ov004_021e227c(void) {
    int running = 1;
    int message;
    if (func_ov004_021e267c() != 0) {
        do {
            func_02091680(10);
            while ((message = func_ov004_021e23ec()) != 0) {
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
    if (data_ov004_02292384 != 0) {
        data_ov004_0229233c(data_ov004_02292384);
        data_ov004_02292384 = 0;
    }
    return 1;
}
