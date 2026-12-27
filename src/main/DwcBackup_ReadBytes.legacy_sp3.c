/* DwcBackup_ReadBytes: invalidate the target buffer, run command 1 through the same
 * callback kickoff and poll loop as func_02043b70, then invalidate again. */
#include <nitro/os_cache.h>
#include <nitro/pxi.h>

typedef unsigned int u32;
extern void PXI_SetFifoRecvCallback(int slot, void *value);
/* NOTE: DwcBackup_RunFifoTransaction.legacy_sp3.c currently defines the third parameter as
 * u32. This caller narrows it to 16 bits and only matches with the parameter
 * itself declared unsigned short; an explicit cast swaps r8 and r9. */
extern int DwcBackup_RunFifoTransaction(u32 state, u32 a, unsigned short b, u32 c);
extern void WaitByLoop(int count);
extern unsigned short Callback_NVRAM(int a0, int a1, int a2);

int DwcBackup_ReadBytes(u32 a, u32 size, void *address) {
    DC_InvalidateRange(address, size);

    while (PXI_IsCallbackReady(4, 1) == 0) {
    }

    PXI_SetFifoRecvCallback(4, (void *)Callback_NVRAM);

    for (;;) {
        if (DwcBackup_RunFifoTransaction(1, a, size, (u32)address) == 1) {
            break;
        }
        WaitByLoop(0x40000);
    }

    DC_InvalidateRange(address, size);
    return 1;
}
