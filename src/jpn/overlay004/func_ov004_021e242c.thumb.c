#pragma thumb on
#include "ov004_warp.h"
/* Empties the ring of messages. */
void func_ov004_021e242c(void) {
    int i;
    int irq = OS_DisableIrq();
    data_ov004_02292398 = 0;
    data_ov004_0229239c = 0;
    for (i = 0; i < 4; i++) data_ov004_022923cc[i] = 0;
    OS_RestoreIrq(irq);
}
