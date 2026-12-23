#pragma thumb on
#include "ov004_warp.h"
/* Leaves the network joined. */
int func_ov004_021e28f8(void) {
    int irq = OS_DisableIrq();
    if (data_ov004_022925bc == 7) {
        if (WCM_DisconnectAsync() == 3) {
            data_ov004_022925bc = 4;
            OS_RestoreIrq(irq);
            return 1;
        }
    }
    OS_RestoreIrq(irq);
    return 0;
}
