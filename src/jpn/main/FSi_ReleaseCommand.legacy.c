#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

void FSi_ReleaseCommand(void *self, int param2) {
    int irqState = OS_DisableIrq();
    void *f0 = *(void **)((char *)self + 0x0);
    void *f4 = *(void **)((char *)self + 0x4);
    if (f0 != 0) {
        *(void **)((char *)f0 + 0x4) = f4;
    }
    if (f4 != 0) {
        *(void **)((char *)f4 + 0x0) = f0;
    }
    *(void **)((char *)self + 0x0) = 0;
    *(void **)((char *)self + 0x4) = *(void **)((char *)self + 0x0);
    *(int *)((char *)self + 0xc) &= ~0x4f;
    *(int *)((char *)self + 0x14) = param2;
    OS_WakeupThread((char *)self + 0x18);
    OS_RestoreIrq(irqState);
}
