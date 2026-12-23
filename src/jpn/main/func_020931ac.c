/* Calls func_020931bc(x) and returns x.
 *
 *     stmdb sp!, {r0, lr}
 *     bl    func_020931bc
 *     ldmia sp!, {r0, lr}
 *     bx    lr
 *
 * Routes through the DEFAULT `.c` rule (mwcc 2.0/sp1p5) — the
 * legacy 1.2/sp2p3 compiler's inline-asm parser rejects the
 * `stmdb sp!`/`ldmia sp!` syntax.
 */

extern void func_020931bc(void);

asm void func_020931ac(void *x) {
    nofralloc
    stmdb sp!, {r0, lr}
    bl    func_020931bc
    ldmia sp!, {r0, lr}
    bx    lr
}
