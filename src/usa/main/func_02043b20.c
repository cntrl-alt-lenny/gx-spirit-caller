/* func_02043b20: spin-wait on a state poll, kick off a callback via
 * PXI_SetFifoRecvCallback, then busy-loop calling func_02043cec until it signals
 * done, sleeping between polls. */

#include <nitro/pxi.h>

extern void PXI_SetFifoRecvCallback(int a0, void *a1);
extern int func_02043cec(int a0, int a1, int a2, int a3);
extern void WaitByLoop(int a0);
extern unsigned short Callback_NVRAM(int a0, int a1, int a2);

int func_02043b20(void) {
    while (PXI_IsCallbackReady(4, 1) == 0) {
    }

    PXI_SetFifoRecvCallback(4, (void *)Callback_NVRAM);

    for (;;) {
        if (func_02043cec(7, 0, 0, 0) == 1) {
            break;
        }
        WaitByLoop(0x40000);
    }

    return 1;
}
