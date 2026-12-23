#pragma thumb on
#include "ov004_warp.h"
/* Joins a network. */
int func_ov004_021e27e0(WMBssDesc *desc, void *wepKey, u32 mode) {
    int irq = OS_DisableIrq();
    data_ov004_022925e8 = mode;
    if (wepKey != 0) {
        func_02094688(wepKey, data_ov004_022925b8, 0x60);
    } else {
        MI_CpuFill8(data_ov004_022925b8, 0, 0x60);
    }
    Copy32(desc, data_ov004_022925dc, sizeof(*desc));
    if (func_ov004_021e2a90() == 1) {
        data_ov004_022925bc = 8;
        OS_RestoreIrq(irq);
        return 1;
    }
    if (data_ov004_022925bc == 3) {
        if (WCM_ConnectAsync(data_ov004_022925dc, data_ov004_022925b8, data_ov004_022925e8) == 3) {
            data_ov004_022925bc = 8;
            OS_RestoreIrq(irq);
            return 1;
        }
    }
    OS_RestoreIrq(irq);
    return 0;
}
