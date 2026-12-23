#pragma thumb on
#include "ov004_warp.h"
/* The driver's handler: puts a message into the ring, unless it is full. */
void func_ov004_021e23b0(int message, int value) {
    if (data_ov004_02292398 + 1 != data_ov004_0229239c && data_ov004_02292398 != data_ov004_0229239c + 3) {
        data_ov004_022923cc[data_ov004_02292398] = message;
        data_ov004_02292398++;
        if (data_ov004_02292398 >= 4) data_ov004_02292398 = 0;
    }
}
