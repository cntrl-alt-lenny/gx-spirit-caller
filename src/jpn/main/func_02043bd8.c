/* func_02043bd8: sibling of func_02043b20 -- same spin-wait/callback
 * kickoff preamble, an extra init call over the caller's two objects,
 * then an infinite busy-loop that returns 1 as soon as func_02043cec
 * signals done. */

#include <nitro/os_cache.h>
#include <nitro/pxi.h>

extern void PXI_SetFifoRecvCallback(int a0, void *a1);
extern int func_02043cec(int a0, int a1, int a2, int a3);
extern void WaitByLoop(int a0);
extern void Callback_NVRAM(void);

int func_02043bd8(int a0, int a1, int a2) {
    while (PXI_IsCallbackReady(4, 1) == 0) {
    }

    PXI_SetFifoRecvCallback(4, (void *)Callback_NVRAM);
    DC_StoreRange(a2, a1);

    for (;;) {
        int result = func_02043cec(2, a0, a1, a2);
        if (result == 1) {
            return result;
        }
        WaitByLoop(0x40000);
    }
}
