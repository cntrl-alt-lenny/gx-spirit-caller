#include "game/hw_registers.h"
#include "game/os_state.h"
#include "game/shared_work.h"
#include "game/pxi_callbacks.h"
#include <nitro/os_irq.h>

void PXI_InitFifo(void) {
    int irq = OS_DisableIrq();
    int i;

    if (gPxiFifoInitialised == 0) {
        gPxiFifoInitialised = 1;
        SharedWork *work = SHARED_WORK;
        work->ready[0] = 0;
        for (i = 0; i < 32; i++) {
            gPxiFifoCallbacks[i] = 0;
        }
        REG_IPCFIFOCNT = IPCFIFOCNT_ENABLE | IPCFIFOCNT_ERROR | IPCFIFOCNT_RECV_IRQ |
            IPCFIFOCNT_SEND_CLEAR;
        OS_ResetRequestIrqMask(0x40000);
        OS_SetIrqFunction(0x40000, PXIi_HandlerRecvFifoNotEmpty);
        OS_EnableIrqMask(0x40000);
        for (i = 0;; i++) {
            int timeout;
            int value = REG_IPCSYNC & 15;

            REG_IPCSYNC = value << 8;
            if (value == 0 && i > 4) {
                break;
            }
            timeout = 1000;
            while ((REG_IPCSYNC & 15) == value) {
                if (timeout <= 0) {
                    i = 0;
                    break;
                }
                timeout--;
            }
        }
    }
    OS_RestoreIrq(irq);
}
