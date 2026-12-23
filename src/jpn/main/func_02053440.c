/* func_02053440: returns self if func_02053460(self) is true, else 0. Fused pop{regs,pc}, no sub sp.
 *
 *     stmdb sp!, {r4, lr}
 *     mov   r4, r0
 *     bl    func_02053460
 *     cmp   r0, #0x0
 *     mvnne r0, #0x0
 *     andne r0, r4, r0
 *     moveq r0, #0x0
 *     ldmia sp!, {r4, pc}
 */

extern int func_02053460(void *self);

asm void *func_02053440(void *self, int unused1) {
    nofralloc
    stmdb sp!, {r4, lr}
    mov r4, r0
    bl func_02053460
    cmp r0, #0x0
    mvnne r0, #0x0
    andne r0, r4, r0
    moveq r0, #0x0
    ldmia sp!, {r4, pc}
}
