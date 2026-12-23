#pragma thumb on
#include "ov004_aoss.h"
/* Leaves the network joined. */
int func_ov004_021deb00(void) {
    int irq = OS_DisableIrq();
    if (data_ov004_02292558 == 7) {
        if (WCM_DisconnectAsync() == 3) {
            data_ov004_02292558 = 4;
            OS_RestoreIrq(irq);
            return 1;
        }
    }
    OS_RestoreIrq(irq);
    return 0;
}
