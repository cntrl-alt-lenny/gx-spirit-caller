/* Sends 48 bytes, twelve words, from src to a hardware queue. port does not move on: the
 * registers of the queue repeat, so three words at a time go to the same place. Assembly, like
 * MI_Copy48B. */
asm void GX_SendFifo48B(const void *src, void *port) {
    ldmia   r0!, {r2, r3, r12}
    stmia   r1, {r2, r3, r12}
    ldmia   r0!, {r2, r3, r12}
    stmia   r1, {r2, r3, r12}
    ldmia   r0!, {r2, r3, r12}
    stmia   r1, {r2, r3, r12}
    ldmia   r0!, {r2, r3, r12}
    stmia   r1, {r2, r3, r12}
    bx      lr
}
