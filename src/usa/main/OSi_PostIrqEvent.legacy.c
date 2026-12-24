/* OSi_PostIrqEvent: pop one entry from the irq-event queue at slot `idx`.
 *
 * **`blx r1` for the callback** — the registered callback may be Thumb.
 * mwcc emits `blx` for an indirect call through a function pointer.
 *
 * **`addne / ldmneia / bxne` predicated-return chain** — mwcc 1.2/sp2p3's
 * natural shape for `if (...) return;` followed by a fall-through call.
 *
 * **Reg-alloc trigger — `int mask = 1 << shift;` MUST be a single
 * expression.** With `int mask = 1; ...; mask <<= shift;` (two-statement
 * form), mwcc allocates a scratch register for the `1` constant and r5
 * receives the shift result only at the end — diverging from orig.
 * Writing it as `1 << data_021023c0[idx]` (load + shift inline) anchors
 * `mask` in callee-saved r5 from the first use, matching orig.
 */

#include "../game/irq_callback.h"
#include <nitro/os_irq.h>

extern unsigned char data_027e0000[];       /* the start of the DTCM; interrupt flags at +0x3ff8 */
extern unsigned short data_021023c0[];      /* slot → bit-shift table */

void OSi_PostIrqEvent(int idx) {
    int mask = 1 << data_021023c0[idx];
    IrqCallback callback = data_021a6274[idx].callback;
    data_021a6274[idx].callback = 0;
    if (callback != 0) {
        callback(data_021a6274[idx].arg);
    }
    *(unsigned int *)((unsigned int)data_027e0000 + 0x3ff8) |= mask;
    if (data_021a6274[idx].enabled != 0) return;
    OS_DisableIrqMask(mask);
}
