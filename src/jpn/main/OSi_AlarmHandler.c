/* Calls OSi_ArrangeTimer(x) and returns x.
 *
 *     stmdb sp!, {r0, lr}
 *     bl    OSi_ArrangeTimer
 *     ldmia sp!, {r0, lr}
 *     bx    lr
 *
 * Routes through the DEFAULT `.c` rule (mwcc 2.0/sp1p5) — the
 * legacy 1.2/sp2p3 compiler's inline-asm parser rejects the
 * `stmdb sp!`/`ldmia sp!` syntax.
 */

extern void OSi_ArrangeTimer(void);

asm void OSi_AlarmHandler(void *x) {
    nofralloc
    stmdb sp!, {r0, lr}
    bl    OSi_ArrangeTimer
    ldmia sp!, {r0, lr}
    bx    lr
}
