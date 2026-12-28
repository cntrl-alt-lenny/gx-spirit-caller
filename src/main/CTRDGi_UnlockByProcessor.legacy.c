/* CTRDGi_UnlockByProcessor: IRQ critical-section tail — run Os_ForwardCartridgeUnlock(a0) once if the
 * guard word is clear, then OS_RestoreIrq(a1->f4). STYLE-A epilogue (1.2/sp2p3).
 * (a0 is forwarded to the guarded call; a1 holds the saved-irq record.) */
#include <nitro/os_irq.h>

extern void Os_ForwardCartridgeUnlock(int);

void CTRDGi_UnlockByProcessor(int lockId, int *irq) {
    if (*irq == 0) {
        Os_ForwardCartridgeUnlock(lockId);
    }
    OS_RestoreIrq(irq[1]);
}
