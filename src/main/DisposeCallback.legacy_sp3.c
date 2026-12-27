/* DisposeCallback: no-op if param1==0. Otherwise, under an IRQ-disabled
 * critical section, run NNS_SndArcSetCurrent(param1), and if param0 matches
 * NNS_SndArcGetFileAddress(param2) also fire NNS_SndArcSetFileAddress(param2, 0); finally
 * re-run NNS_SndArcSetCurrent() on the first call's own result before
 * restoring interrupts. */
#include <nitro/os_irq.h>
#include <nnsys/snd_arc.h>

extern int NNS_SndArcSetCurrent(int new_val);

void DisposeCallback(int param0, int param1, int param2) {
    int r;
    int irq_state;

    if (param1 == 0) {
        return;
    }
    irq_state = OS_DisableIrq();
    r = NNS_SndArcSetCurrent(param1);
    if (param0 == NNS_SndArcGetFileAddress(param2)) {
        NNS_SndArcSetFileAddress(param2, 0);
    }
    NNS_SndArcSetCurrent(r);
    OS_RestoreIrq(irq_state);
}
