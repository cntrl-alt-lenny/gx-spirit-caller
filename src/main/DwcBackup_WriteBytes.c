#include "game/types.h"
/* DwcBackup_WriteBytes: sibling of func_02043b70 -- same spin-wait/callback
 * kickoff preamble, an extra init call over the caller's two objects,
 * then an infinite busy-loop that returns 1 as soon as DwcBackup_RunFifoTransaction
 * signals done. */

#include <nitro/os_cache.h>
#include <nitro/pxi.h>

extern void PXI_SetFifoRecvCallback(int slot, void *value);
extern int DwcBackup_RunFifoTransaction(int state, int a1, int a2, int a3);
extern void WaitByLoop(int count);
extern unsigned short Callback_NVRAM(int a0, int a1, int a2);

void DwcBackup_WriteBytes(u32 a0, u32 a1, void *a2) {
    while (PXI_IsCallbackReady(4, 1) == 0) {
    }

    PXI_SetFifoRecvCallback(4, (void *)Callback_NVRAM);
    DC_StoreRange(a2, a1);

    for (;;) {
        if (DwcBackup_RunFifoTransaction(2, a0, a1, (u32)a2) == 1) {
            return;
        }
        WaitByLoop(0x40000);
    }
}
