#include <nitro/os_irq.h>
#include <nnsys/snd_arc.h>

extern int NNS_SndArcSetCurrent(int new_val); /* returns the one before */

/* For a block of a sound heap that is given up: the sound archive forgets the address of the file
 * if it still is this block. */
void DisposeCallback(void *memory, int arc, int file) {
    int previous;
    int irq;

    if (arc == 0) {
        return;
    }
    irq = OS_DisableIrq();
    previous = NNS_SndArcSetCurrent(arc);
    if (memory == NNS_SndArcGetFileAddress(file)) {
        NNS_SndArcSetFileAddress(file, 0);
    }
    NNS_SndArcSetCurrent(previous);
    OS_RestoreIrq(irq);
}
