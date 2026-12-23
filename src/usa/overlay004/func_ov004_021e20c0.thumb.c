#pragma thumb on
#include "ov004_warp.h"
/* Leaves the network. */
void func_ov004_021e20c0(void) {
    int running = 1;
    int message;
    if (data_ov004_02292350 != 0) {
        if (func_ov004_021e26e4() != 0) {
            do {
                func_02091680(10);
                while ((message = func_ov004_021e23ec()) != 0) {
                    switch (message) {
                    case 4:
                    case 5:
                        break;
                    case 14:
                        running = 0;
                        break;
                    default:
                        running = 0;
                        break;
                    }
                }
            } while (running);
        }
        data_ov004_02292350 = 0;
    }
    if (data_ov004_02292354 != 0) {
        data_ov004_02292354 = 0;
        func_0206e73c();
    }
}
