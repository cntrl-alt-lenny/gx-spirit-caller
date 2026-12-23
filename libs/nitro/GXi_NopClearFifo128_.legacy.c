/* Sends 128 zero words to a hardware queue, four at a time to the same place. Assembly: the
 * compiler does not store several registers at once from single values. */
asm void GXi_NopClearFifo128_(void *port) {
    mov     r1, #0
    mov     r2, #0
    mov     r3, #0
    mov     r12, #0
    stmia   r0, {r1, r2, r3, r12}
    stmia   r0, {r1, r2, r3, r12}
    stmia   r0, {r1, r2, r3, r12}
    stmia   r0, {r1, r2, r3, r12}
    stmia   r0, {r1, r2, r3, r12}
    stmia   r0, {r1, r2, r3, r12}
    stmia   r0, {r1, r2, r3, r12}
    stmia   r0, {r1, r2, r3, r12}
    stmia   r0, {r1, r2, r3, r12}
    stmia   r0, {r1, r2, r3, r12}
    stmia   r0, {r1, r2, r3, r12}
    stmia   r0, {r1, r2, r3, r12}
    stmia   r0, {r1, r2, r3, r12}
    stmia   r0, {r1, r2, r3, r12}
    stmia   r0, {r1, r2, r3, r12}
    stmia   r0, {r1, r2, r3, r12}
    stmia   r0, {r1, r2, r3, r12}
    stmia   r0, {r1, r2, r3, r12}
    stmia   r0, {r1, r2, r3, r12}
    stmia   r0, {r1, r2, r3, r12}
    stmia   r0, {r1, r2, r3, r12}
    stmia   r0, {r1, r2, r3, r12}
    stmia   r0, {r1, r2, r3, r12}
    stmia   r0, {r1, r2, r3, r12}
    stmia   r0, {r1, r2, r3, r12}
    stmia   r0, {r1, r2, r3, r12}
    stmia   r0, {r1, r2, r3, r12}
    stmia   r0, {r1, r2, r3, r12}
    stmia   r0, {r1, r2, r3, r12}
    stmia   r0, {r1, r2, r3, r12}
    stmia   r0, {r1, r2, r3, r12}
    stmia   r0, {r1, r2, r3, r12}
    bx      lr
}
