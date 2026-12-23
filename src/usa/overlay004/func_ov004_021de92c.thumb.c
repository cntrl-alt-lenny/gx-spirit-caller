#pragma thumb on
#include "ov004_aoss.h"
/* Ends the scan. */
int func_ov004_021de92c(void) {
    int irq = OS_DisableIrq();
    if (data_ov004_022922f8 == 5) {
        if (WCM_SearchAsync(0, 0, 0) == 3) {
            data_ov004_022922f8 = 4;
            OS_RestoreIrq(irq);
            return 1;
        }
    }
    OS_RestoreIrq(irq);
    return 0;
}
