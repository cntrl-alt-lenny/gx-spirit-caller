#pragma thumb on
#include "ov004_warp.h"
/* Leaves the network. */
void func_ov004_021e22d4(void) {
    int running = 1;
    int message;
    if (data_ov004_022925b0 != 0) {
        if (func_ov004_021e28f8() != 0) {
            do {
                func_02091768(10);
                while ((message = func_ov004_021e2600()) != 0) {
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
        data_ov004_022925b0 = 0;
    }
    if (data_ov004_022925b4 != 0) {
        data_ov004_022925b4 = 0;
        func_0206e7b0();
    }
}
