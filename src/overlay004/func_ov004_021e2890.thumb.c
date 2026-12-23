#pragma thumb on
#include "ov004_warp.h"
/* Shuts the wireless driver down. */
int func_ov004_021e2890(void) {
    int irq = OS_DisableIrq();
    if (data_ov004_022925bc == 3) {
        if (WCM_CleanupAsync() != 3) {
            OS_RestoreIrq(irq);
            return 0;
        }
        data_ov004_022925bc = 2;
        OS_RestoreIrq(irq);
        return 1;
    }
    if (func_ov004_021e2a90() == 1) {
        data_ov004_022925bc = 2;
        OS_RestoreIrq(irq);
        return 1;
    }
    OS_RestoreIrq(irq);
    return 0;
}
