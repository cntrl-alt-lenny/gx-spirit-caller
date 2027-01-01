/* Transposes a 3x3 matrix into a 4x3 one, whose translation becomes 0. In assembly because no C
 * gives the original's code. */

asm void Matrix_TransposeBasis(int *in, int *out) {
    nofralloc
    stmdb sp!, {r4, r5, r6, r7, r8, r9}
    ldmia r0, {r2, r3, r4, r5, r6, r7, r8, r9, ip}
    stmia r1!, {r2, r5, r8}
    stmia r1!, {r3, r6, r9}
    stmia r1!, {r4, r7, ip}
    mov r0, #0x0
    str r0, [r1]
    str r0, [r1, #0x4]
    str r0, [r1, #0x8]
    ldmia sp!, {r4, r5, r6, r7, r8, r9}
    bx lr
}
