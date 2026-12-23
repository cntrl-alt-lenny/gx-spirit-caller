/* CTRDGi_UnlockByProcessor: IRQ critical-section tail — run func_02090774(a0) once if the
 * guard word is clear, then OS_RestoreIrq(a1->f4). STYLE-A epilogue (1.2/sp2p3).
 * (a0 is forwarded to the guarded call; a1 holds the saved-irq record.) */
#include <nitro/os_irq.h>

extern void func_02090774(int);
void CTRDGi_UnlockByProcessor(int a0, int *a1){
    if (*a1 == 0) func_02090774(a0);
    OS_RestoreIrq(a1[1]);
}
