#pragma thumb on
#include "ov004_warp.h"
/* Takes the next message out of the ring; 0 for none. */
int func_ov004_021e23ec(void) {
    int message;
    int irq = OS_DisableIrq();
    if (data_ov004_02292398 == data_ov004_0229239c) {
        message = 0;
    } else {
        message = data_ov004_022923cc[data_ov004_0229239c];
        data_ov004_0229239c++;
        if (data_ov004_0229239c >= 4) data_ov004_0229239c = 0;
    }
    OS_RestoreIrq(irq);
    return message;
}
