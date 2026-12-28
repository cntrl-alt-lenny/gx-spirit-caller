#include <nitro/os_time.h>
#include <nitro/pxi.h>

extern int IsCommandAvailable(void);
extern void PxiFifoCallback(int dummy, void *arg1);
extern void PXI_SetFifoRecvCallback(int slot, void (*value)(int, unsigned int, int));

void InitPXI(void) {
    PXI_SetFifoRecvCallback(7, (void (*)(int, unsigned int, int))PxiFifoCallback);
    if (IsCommandAvailable() == 0) {
        return;
    }
    if (PXI_IsCallbackReady(7, 1) != 0) {
        return;
    }
    do {
        OS_SpinWait(100);
    } while (PXI_IsCallbackReady(7, 1) == 0);
}
