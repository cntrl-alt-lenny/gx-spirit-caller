#pragma thumb on
#include "ov004_warp.h"
/* Leaves the network joined. */
int func_ov004_021e26e4(void) {
    int irq = OS_DisableIrq();
    if (data_ov004_0229235c == 7) {
        if (WCM_DisconnectAsync() == 3) {
            data_ov004_0229235c = 4;
            OS_RestoreIrq(irq);
            return 1;
        }
    }
    OS_RestoreIrq(irq);
    return 0;
}
