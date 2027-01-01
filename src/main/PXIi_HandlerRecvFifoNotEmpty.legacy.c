#include "game/hw_registers.h"
#include "game/pxi_callbacks.h"
#include <nitro/os_irq.h>

void PXIi_HandlerRecvFifoNotEmpty(void) {
    PxiWord word;
    int status;

    for (;;) {
        if (REG_IPCFIFOCNT & IPCFIFOCNT_ERROR) {
            REG_IPCFIFOCNT |= IPCFIFOCNT_ENABLE | IPCFIFOCNT_ERROR;
            status = -3;
        } else {
            int irq = OS_DisableIrq();

            if (REG_IPCFIFOCNT & IPCFIFOCNT_RECV_EMPTY) {
                OS_RestoreIrq(irq);
                status = -4;
            } else {
                word.raw = REG_IPCFIFORECV;
                OS_RestoreIrq(irq);
                status = 0;
            }
        }
        if (status == -4) {
            return;
        }
        if (status == -3) {
            continue;
        }
        if (word.bits.tag != 0) {
            void (*handler)(int, unsigned int, int) = gPxiFifoCallbacks[word.bits.tag];
            if (handler != 0) {
                handler(word.bits.tag, word.bits.data, word.bits.error);
            } else if (word.bits.error == 0) {
                word.raw |= 0x20;
                if (REG_IPCFIFOCNT & IPCFIFOCNT_ERROR) {
                    REG_IPCFIFOCNT |= IPCFIFOCNT_ENABLE | IPCFIFOCNT_ERROR;
                } else {
                    int irq = OS_DisableIrq();

                    if (REG_IPCFIFOCNT & IPCFIFOCNT_SEND_FULL) {
                        OS_RestoreIrq(irq);
                    } else {
                        REG_IPCFIFOSEND = word.raw;
                        OS_RestoreIrq(irq);
                    }
                }
            }
        }
    }
}
