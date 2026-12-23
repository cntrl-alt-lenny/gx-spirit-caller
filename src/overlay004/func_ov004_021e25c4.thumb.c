#pragma thumb on
#include "ov004_warp.h"
/* The driver's handler: puts a message into the ring, unless it is full. */
void func_ov004_021e25c4(int message, int value) {
    if (data_ov004_022925f8 + 1 != data_ov004_022925fc && data_ov004_022925f8 != data_ov004_022925fc + 3) {
        data_ov004_0229262c[data_ov004_022925f8] = message;
        data_ov004_022925f8++;
        if (data_ov004_022925f8 >= 4) data_ov004_022925f8 = 0;
    }
}
