#pragma thumb on
#include "ov004_warp.h"

/* Empties the ring of messages. */
void Ov004_ClearWarpMessages(void) {
    int i;
    int irq = OS_DisableIrq();

    gOv004_WarpMessageIn = 0;
    gOv004_WarpMessageNext = 0;
    for (i = 0; i < 4; i++) {
        gOv004_WarpMessages[i] = 0;
    }
    OS_RestoreIrq(irq);
}
