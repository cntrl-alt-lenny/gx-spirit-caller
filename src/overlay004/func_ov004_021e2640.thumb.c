#pragma thumb on
#include "ov004_warp.h"
/* Empties the ring of messages. */
void func_ov004_021e2640(void) {
    int i;
    int irq = OS_DisableIrq();
    data_ov004_022925f8 = 0;
    data_ov004_022925fc = 0;
    for (i = 0; i < 4; i++) data_ov004_0229262c[i] = 0;
    OS_RestoreIrq(irq);
}
