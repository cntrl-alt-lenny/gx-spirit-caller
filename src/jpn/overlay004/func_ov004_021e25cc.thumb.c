#pragma thumb on
#include "ov004_warp.h"
/* Joins a network. */
int func_ov004_021e25cc(WMBssDesc *desc, void *wepKey, u32 mode) {
    int irq = OS_DisableIrq();
    data_ov004_02292388 = mode;
    if (wepKey != 0) {
        func_02094688(wepKey, data_ov004_02292358, 0x60);
    } else {
        MI_CpuFill8(data_ov004_02292358, 0, 0x60);
    }
    Copy32(desc, data_ov004_0229237c, sizeof(*desc));
    if (func_ov004_021e287c() == 1) {
        data_ov004_0229235c = 8;
        OS_RestoreIrq(irq);
        return 1;
    }
    if (data_ov004_0229235c == 3) {
        if (WCM_ConnectAsync(data_ov004_0229237c, data_ov004_02292358, data_ov004_02292388) == 3) {
            data_ov004_0229235c = 8;
            OS_RestoreIrq(irq);
            return 1;
        }
    }
    OS_RestoreIrq(irq);
    return 0;
}
