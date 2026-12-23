#pragma thumb on
#include "ov004_warp.h"
/* Starts the wireless driver. The memory holds the key, the configuration, the
 * manager's work, the network to join and the receive buffer. */
int func_ov004_021e24d4(void (*handler)(int message, int value), void *memory, int size) {
    int irq = OS_DisableIrq();
    data_ov004_02292358 = memory;
    data_ov004_02292338 = (WCMConfig *)ALIGN_AFTER(memory, 0x60, 4);
    data_ov004_0229236c = (u8 *)ALIGN_AFTER(data_ov004_02292338, sizeof(WCMConfig), 32);
    data_ov004_0229237c = (WMBssDesc *)ALIGN_AFTER(data_ov004_0229236c, 0x2300, 32);
    data_ov004_02292338->buffer = (void *)ALIGN_AFTER(data_ov004_0229237c, sizeof(WMBssDesc), 32);
    data_ov004_02292338->size = (u32)memory + size - (u32)data_ov004_02292338->buffer;
    data_ov004_02292338->bufferMode = 0;
    data_ov004_02292338->dma = 3;
    data_ov004_022923b0 = handler;
    if (data_ov004_0229235c == 0) {
        if (func_0207c198(data_ov004_0229236c, 0x2300) != 0) {
            OS_RestoreIrq(irq);
            return 0;
        }
        data_ov004_0229235c = 1;
    }
    if (data_ov004_0229235c == 1) {
        if (func_0207beec(data_ov004_02292338, func_ov004_021e2900) != 3) {
            OS_RestoreIrq(irq);
            return 0;
        }
        data_ov004_0229235c = 4;
        OS_RestoreIrq(irq);
        return 1;
    }
    OS_RestoreIrq(irq);
    return 0;
}
