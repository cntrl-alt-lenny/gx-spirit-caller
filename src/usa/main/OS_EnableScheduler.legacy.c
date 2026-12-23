/* OS_EnableScheduler: IRQ-bracketed pre-decrement counter — if
 * `data_021a62dc != 0`, decrement and return old value; else 0.
 *
 * 13 insns + 1 pool word = 0x38 bytes. Routed via `.legacy.c`
 * (mwcc 1.2/sp2p3) for the Style A epilogue
 * (`stmdb {r4, lr}; ...; ldmia {r4, lr}; bx lr`); mwcc 2.0/sp1p5
 * defaults to Style B (`stmdb {r3, r4, lr}; ...; ldmia {r3, r4, pc}`).
 */

#include <nitro/os_irq.h>

extern unsigned int data_021a62dc;

unsigned int OS_EnableScheduler(void) {
    int saved = OS_DisableIrq();
    unsigned int v = 0;
    unsigned int c = data_021a62dc;
    if (c != 0) {
        v = c;
        data_021a62dc = c - 1;
    }
    OS_RestoreIrq(saved);
    return v;
}
