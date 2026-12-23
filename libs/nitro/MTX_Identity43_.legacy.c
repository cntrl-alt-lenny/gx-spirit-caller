#include <nitro/fx_mtx.h>

/* Makes a 3x3 matrix with a translation row the identity matrix. r2 is 1.0. Assembly: the
 * compiler does not store several registers at once from single values. */
asm void MTX_Identity43_(MtxFx43 *mtx) {
    mov     r2, #0x1000
    mov     r3, #0
    stmia   r0!, {r2, r3}
    mov     r1, #0
    stmia   r0!, {r1, r3}
    stmia   r0!, {r2, r3}
    stmia   r0!, {r1, r3}
    stmia   r0!, {r2, r3}
    stmia   r0!, {r1, r3}
    bx      lr
}
