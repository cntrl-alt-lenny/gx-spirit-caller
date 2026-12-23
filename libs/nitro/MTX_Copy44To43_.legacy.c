#include <nitro/fx_mtx.h>

/* Copies a 4x4 matrix to a 4x3 matrix: of each row the first three words. Assembly: the compiler
 * copies with r0 to r3 and never with r2, r3 and r12. */
asm void MTX_Copy44To43_(const void *src, MtxFx43 *dst) {
    ldmia   r0!, {r2, r3, r12}
    add     r0, r0, #4
    stmia   r1!, {r2, r3, r12}
    ldmia   r0!, {r2, r3, r12}
    add     r0, r0, #4
    stmia   r1!, {r2, r3, r12}
    ldmia   r0!, {r2, r3, r12}
    add     r0, r0, #4
    stmia   r1!, {r2, r3, r12}
    ldmia   r0!, {r2, r3, r12}
    add     r0, r0, #4
    stmia   r1!, {r2, r3, r12}
    bx      lr
}
