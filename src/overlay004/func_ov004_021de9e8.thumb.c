#pragma thumb on
#include "ov004_aoss.h"
/* Joins a network. */
int func_ov004_021de9e8(WMBssDesc *desc, void *wepKey, u32 mode) {
    int irq = OS_DisableIrq();
    data_ov004_0229254c = mode;
    if (wepKey != 0) {
        func_02094688(wepKey, data_ov004_02292564, 0x50);
    } else {
        MI_CpuFill8(data_ov004_02292564, 0, 0x50);
    }
    Copy32(desc, data_ov004_02292560, sizeof(*desc));
    if (func_ov004_021dece4() == 1) {
        data_ov004_02292558 = 8;
        OS_RestoreIrq(irq);
        return 1;
    }
    if (data_ov004_02292558 == 3) {
        if (WCM_ConnectAsync(data_ov004_02292560, data_ov004_02292564, data_ov004_0229254c) == 3) {
            data_ov004_02292558 = 8;
            OS_RestoreIrq(irq);
            return 1;
        }
    }
    OS_RestoreIrq(irq);
    return 0;
}
