#include <nitro/os_irq.h>
#include <nitro/pxi.h>

struct S0209a210 {
    void (*f0)(int, int, int);
    unsigned char pad4[0x34 - 0x4];
    volatile unsigned short f34;
    volatile unsigned short f36;
};
extern struct S0209a210 data_021a82b4;

void TP_RequestSamplingAsync(void) {
    int state = OS_DisableIrq();
    int ok = PXI_SendWordByFifo(6, 0x3000000, 0) >= 0;

    if (!ok) {
        OS_RestoreIrq(state);
        data_021a82b4.f34 |= 1;
        if (data_021a82b4.f0 != 0) {
            data_021a82b4.f0(0, 4, 0);
        }
        return;
    }

    data_021a82b4.f36 |= 1;
    data_021a82b4.f34 &= ~1;
    OS_RestoreIrq(state);
}
