#pragma thumb on
#include "ov004_aoss.h"
/* Joins a network. */
int func_ov004_021de7d4(WMBssDesc *desc, void *wepKey, u32 mode) {
    int irq = OS_DisableIrq();
    data_ov004_022922ec = mode;
    if (wepKey != 0) {
        func_02094688(wepKey, data_ov004_02292304, 0x50);
    } else {
        MI_CpuFill8(data_ov004_02292304, 0, 0x50);
    }
    Copy32(desc, data_ov004_02292300, sizeof(*desc));
    if (func_ov004_021dead0() == 1) {
        data_ov004_022922f8 = 8;
        OS_RestoreIrq(irq);
        return 1;
    }
    if (data_ov004_022922f8 == 3) {
        if (WCM_ConnectAsync(data_ov004_02292300, data_ov004_02292304, data_ov004_022922ec) == 3) {
            data_ov004_022922f8 = 8;
            OS_RestoreIrq(irq);
            return 1;
        }
    }
    OS_RestoreIrq(irq);
    return 0;
}
