/* func_02043b20: spin-wait on a state poll, kick off a callback via
 * PXI_SetFifoRecvCallback, then busy-loop calling DwcBackup_RunFifoTransaction until it signals
 * done, sleeping between polls. */

#include <nitro/pxi.h>

extern void PXI_SetFifoRecvCallback(int slot, void *value);
extern int DwcBackup_RunFifoTransaction(int state, int a1, int a2, int a3);
extern void WaitByLoop(int count);
extern unsigned short Callback_NVRAM(int a0, int a1, int a2);

int func_02043b20(void) {
    while (PXI_IsCallbackReady(4, 1) == 0) {
    }

    PXI_SetFifoRecvCallback(4, (void *)Callback_NVRAM);

    for (;;) {
        if (DwcBackup_RunFifoTransaction(7, 0, 0, 0) == 1) {
            break;
        }
        WaitByLoop(0x40000);
    }

    return 1;
}
