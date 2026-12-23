#pragma thumb on
#include "ov004_aoss.h"
/* Shuts the wireless driver down. */
int func_ov004_021de884(void) {
    int irq = OS_DisableIrq();
    if (data_ov004_022922f8 == 3) {
        if (WCM_CleanupAsync() != 3) {
            OS_RestoreIrq(irq);
            return 0;
        }
        data_ov004_022922f8 = 2;
        OS_RestoreIrq(irq);
        return 1;
    }
    if (func_ov004_021dead0() == 1) {
        data_ov004_022922f8 = 2;
        OS_RestoreIrq(irq);
        return 1;
    }
    OS_RestoreIrq(irq);
    return 0;
}
