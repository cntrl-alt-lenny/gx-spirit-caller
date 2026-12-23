#include <nitro/pxi.h>

extern void WaitByLoop(int count);

void func_0209d394(int a, int count) {
    if (PXI_SendWordByFifo(14, a, 0) == 0) {
        return;
    }
    do {
        WaitByLoop(count);
    } while (PXI_SendWordByFifo(14, a, 0) != 0);
}
