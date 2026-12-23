#pragma thumb on
#include "ov004_aoss.h"
/* Starts the wireless driver. The memory holds the key, the configuration, the
 * manager's work, the network to join and the receive buffer. */
int func_ov004_021de8f0(void (*handler)(int message, int value), void *memory, int size) {
    int irq = OS_DisableIrq();
    data_ov004_02292564 = memory;
    data_ov004_02292548 = (WCMConfig *)ALIGN_AFTER(memory, 0x50, 4);
    data_ov004_02292540 = (u8 *)ALIGN_AFTER(data_ov004_02292548, sizeof(WCMConfig), 32);
    data_ov004_02292560 = (WMBssDesc *)ALIGN_AFTER(data_ov004_02292540, 0x2300, 32);
    data_ov004_02292548->buffer = (void *)ALIGN_AFTER(data_ov004_02292560, sizeof(WMBssDesc), 32);
    data_ov004_02292548->size = (u32)memory + size - (u32)data_ov004_02292548->buffer;
    data_ov004_02292548->bufferMode = 0;
    data_ov004_02292548->dma = 3;
    data_ov004_0229255c = handler;
    if (data_ov004_02292558 == 0) {
        if (func_0207c280(data_ov004_02292540, 0x2300) != 0) {
            OS_RestoreIrq(irq);
            return 0;
        }
        data_ov004_02292558 = 1;
    }
    if (data_ov004_02292558 == 1) {
        if (func_0207bfd4(data_ov004_02292548, func_ov004_021ded68) != 3) {
            OS_RestoreIrq(irq);
            return 0;
        }
        data_ov004_02292558 = 4;
        OS_RestoreIrq(irq);
        return 1;
    }
    OS_RestoreIrq(irq);
    return 0;
}
