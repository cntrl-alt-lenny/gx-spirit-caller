#pragma thumb on
#include "ov004_warp.h"
/* Starts the wireless driver. The memory holds the key, the configuration, the
 * manager's work, the network to join and the receive buffer. */
int func_ov004_021e26e8(void (*handler)(int message, int value), void *memory, int size) {
    int irq = OS_DisableIrq();
    data_ov004_022925b8 = memory;
    data_ov004_02292598 = (WCMConfig *)ALIGN_AFTER(memory, 0x60, 4);
    data_ov004_022925cc = (u8 *)ALIGN_AFTER(data_ov004_02292598, sizeof(WCMConfig), 32);
    data_ov004_022925dc = (WMBssDesc *)ALIGN_AFTER(data_ov004_022925cc, 0x2300, 32);
    data_ov004_02292598->buffer = (void *)ALIGN_AFTER(data_ov004_022925dc, sizeof(WMBssDesc), 32);
    data_ov004_02292598->size = (u32)memory + size - (u32)data_ov004_02292598->buffer;
    data_ov004_02292598->bufferMode = 0;
    data_ov004_02292598->dma = 3;
    data_ov004_02292610 = handler;
    if (data_ov004_022925bc == 0) {
        if (func_0207c280(data_ov004_022925cc, 0x2300) != 0) {
            OS_RestoreIrq(irq);
            return 0;
        }
        data_ov004_022925bc = 1;
    }
    if (data_ov004_022925bc == 1) {
        if (func_0207bfd4(data_ov004_02292598, func_ov004_021e2b14) != 3) {
            OS_RestoreIrq(irq);
            return 0;
        }
        data_ov004_022925bc = 4;
        OS_RestoreIrq(irq);
        return 1;
    }
    OS_RestoreIrq(irq);
    return 0;
}
