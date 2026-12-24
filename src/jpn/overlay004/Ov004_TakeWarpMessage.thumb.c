#pragma thumb on
#include "ov004_warp.h"

/* Takes the next message out of the ring; 0 for none. */
int Ov004_TakeWarpMessage(void) {
    int message;
    int irq = OS_DisableIrq();

    if (gOv004_WarpMessageIn == gOv004_WarpMessageNext) {
        message = 0;
    } else {
        message = gOv004_WarpMessages[gOv004_WarpMessageNext];
        gOv004_WarpMessageNext++;
        if (gOv004_WarpMessageNext >= 4) {
            gOv004_WarpMessageNext = 0;
        }
    }
    OS_RestoreIrq(irq);
    return message;
}
