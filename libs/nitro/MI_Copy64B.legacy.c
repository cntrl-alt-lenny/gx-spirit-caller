/* Copies 64 bytes, sixteen words, from src to dst. Assembly: the compiler copies with r0 to r3
 * and never with r2, r3 and r12. */
asm void MI_Copy64B(const void *src, void *dst) {
    ldmia   r0!, {r2, r3, r12}
    stmia   r1!, {r2, r3, r12}
    ldmia   r0!, {r2, r3, r12}
    stmia   r1!, {r2, r3, r12}
    ldmia   r0!, {r2, r3, r12}
    stmia   r1!, {r2, r3, r12}
    ldmia   r0!, {r2, r3, r12}
    stmia   r1!, {r2, r3, r12}
    ldmia   r0, {r0, r2, r3, r12}
    stmia   r1!, {r0, r2, r3, r12}
    bx      lr
}
