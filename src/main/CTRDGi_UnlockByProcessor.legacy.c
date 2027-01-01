/* Gives the cartridge slot back, unless the record that Cartridge_WaitForLock filled
 * says that this processor had it already, and restores the interrupts kept in it. */
#include <nitro/os_irq.h>

extern void Os_ForwardCartridgeUnlock(int);

void CTRDGi_UnlockByProcessor(int lockId, int *irq) {
    if (*irq == 0) {
        Os_ForwardCartridgeUnlock(lockId);
    }
    OS_RestoreIrq(irq[1]);
}
