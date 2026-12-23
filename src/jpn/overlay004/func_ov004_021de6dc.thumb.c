#pragma thumb on
#include "ov004_aoss.h"
/* Starts the wireless driver. The memory holds the key, the configuration, the
 * manager's work, the network to join and the receive buffer. */
int func_ov004_021de6dc(void (*handler)(int message, int value), void *memory, int size) {
    int irq = OS_DisableIrq();
    data_ov004_02292304 = memory;
    data_ov004_022922e8 = (WCMConfig *)ALIGN_AFTER(memory, 0x50, 4);
    data_ov004_022922e0 = (u8 *)ALIGN_AFTER(data_ov004_022922e8, sizeof(WCMConfig), 32);
    data_ov004_02292300 = (WMBssDesc *)ALIGN_AFTER(data_ov004_022922e0, 0x2300, 32);
    data_ov004_022922e8->buffer = (void *)ALIGN_AFTER(data_ov004_02292300, sizeof(WMBssDesc), 32);
    data_ov004_022922e8->size = (u32)memory + size - (u32)data_ov004_022922e8->buffer;
    data_ov004_022922e8->bufferMode = 0;
    data_ov004_022922e8->dma = 3;
    data_ov004_022922fc = handler;
    if (data_ov004_022922f8 == 0) {
        if (func_0207c198(data_ov004_022922e0, 0x2300) != 0) {
            OS_RestoreIrq(irq);
            return 0;
        }
        data_ov004_022922f8 = 1;
    }
    if (data_ov004_022922f8 == 1) {
        if (func_0207beec(data_ov004_022922e8, func_ov004_021deb54) != 3) {
            OS_RestoreIrq(irq);
            return 0;
        }
        data_ov004_022922f8 = 4;
        OS_RestoreIrq(irq);
        return 1;
    }
    OS_RestoreIrq(irq);
    return 0;
}
