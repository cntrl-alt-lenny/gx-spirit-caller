/* func_0205da2c: hash of an int key for a table of `size` buckets, the
 * remainder that the compiler's _s32_div_f returns in r1. `size` arrives
 * in r1 and goes straight to the divide.
 *
 *     stmdb sp!, {lr}
 *     sub   sp, sp, #0x4
 *     ldr   r0, [r0, #0x0]
 *     bl    _s32_div_f
 *     mov   r0, r1
 *     add   sp, sp, #0x4
 *     ldmfd sp!, {pc}
 *
 * 7 insns / 0x1c bytes.
 *
 * **Routing: `.legacy_sp3.c` (mwcc 1.2/sp4).** The orig shape
 * `push {lr}; sub sp, #4; ...; add sp, #4; pop {pc}` is the
 * "sp3 prologue with Style B `pop {regs, pc}` epilogue" pattern
 * documented in `docs/research/sp3-routing-decision.md`.
 *
 * Routing comparison (verified empirically for this function):
 *   - `.c`       (mwcc 2.0/sp1p5): compact `push {r3, lr}; ...;
 *                pop {r3, pc}` — 5 insns, uses r3 as alignment pad.
 *                Wrong shape.
 *   - `.legacy.c` (mwcc 1.2/sp2p3): explicit `push {lr}; sub sp,#4;
 *                ...; add sp,#4; pop {lr}; bx lr` — 8 insns, Style A
 *                epilogue. Wrong shape (Style A vs Style B).
 *   - `.legacy_sp3.c` (mwcc 1.2/sp4): explicit `push {lr}; sub sp,#4;
 *                ...; add sp,#4; pop {pc}` — 7 insns, Style B epilogue.
 *                ✓ MATCH.
 *
 * Brief 198 permuter best score 315 (didn't converge); brief 201
 * manually closed via routing.
 */

int func_0205da2c(int *key, int size) {
    return *key % size;
}
