#include <nitro/fx_mtx.h>

/* Copies a 4x3 matrix to a 4x4 matrix and adds the last column 0, 0, 0, 1.0 from r12. Assembly:
 * the compiler does not store several registers at once from single values. */
asm void MTX_Copy43To44_(const MtxFx43 *src, void *dst) {
    stmfd   sp!, {r4}
    mov     r12, #0
    ldmia   r0!, {r2, r3, r4}
    stmia   r1!, {r2, r3, r4, r12}
    ldmia   r0!, {r2, r3, r4}
    stmia   r1!, {r2, r3, r4, r12}
    ldmia   r0!, {r2, r3, r4}
    stmia   r1!, {r2, r3, r4, r12}
    mov     r12, #0x1000
    ldmia   r0!, {r2, r3, r4}
    stmia   r1!, {r2, r3, r4, r12}
    ldmfd   sp!, {r4}
    bx      lr
}
