#pragma thumb on
#include "ov004_warp.h"
/* Takes the next message out of the ring; 0 for none. */
int func_ov004_021e2600(void) {
    int message;
    int irq = OS_DisableIrq();
    if (data_ov004_022925f8 == data_ov004_022925fc) {
        message = 0;
    } else {
        message = data_ov004_0229262c[data_ov004_022925fc];
        data_ov004_022925fc++;
        if (data_ov004_022925fc >= 4) data_ov004_022925fc = 0;
    }
    OS_RestoreIrq(irq);
    return message;
}
