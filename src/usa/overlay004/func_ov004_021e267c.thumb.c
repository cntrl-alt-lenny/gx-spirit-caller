#pragma thumb on
#include "ov004_warp.h"
/* Shuts the wireless driver down. */
int func_ov004_021e267c(void) {
    int irq = OS_DisableIrq();
    if (data_ov004_0229235c == 3) {
        if (WCM_CleanupAsync() != 3) {
            OS_RestoreIrq(irq);
            return 0;
        }
        data_ov004_0229235c = 2;
        OS_RestoreIrq(irq);
        return 1;
    }
    if (func_ov004_021e287c() == 1) {
        data_ov004_0229235c = 2;
        OS_RestoreIrq(irq);
        return 1;
    }
    OS_RestoreIrq(irq);
    return 0;
}
