#include <nitro/os_irq.h>

extern void PXIi_HandlerRecvFifoNotEmpty(void);
extern unsigned short gPxiFifoInitialised;
extern void (*gPxiFifoCallbacks[])(int, unsigned int, int);

typedef struct {
    char pad[0x388];
    int flags;
} Kernel;

void PXI_InitFifo(void) {
    int irq = OS_DisableIrq();
    int i;

    if (gPxiFifoInitialised == 0) {
        gPxiFifoInitialised = 1;
        int *block = (int *)0x027ffc00;

        block[226] = 0;
        for (i = 0; i < 32; i++) {
            gPxiFifoCallbacks[i] = 0;
        }
        *(volatile unsigned short *)0x04000184 = 0xc408;
        OS_ResetRequestIrqMask(0x40000);
        OS_SetIrqFunction(0x40000, PXIi_HandlerRecvFifoNotEmpty);
        OS_EnableIrqMask(0x40000);
        for (i = 0;; i++) {
            int timeout;
            int value = *(volatile unsigned short *)0x04000180 & 15;

            *(volatile unsigned short *)0x04000180 = value << 8;
            if (value == 0 && i > 4) {
                break;
            }
            timeout = 1000;
            while ((*(volatile unsigned short *)0x04000180 & 15) == value) {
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
