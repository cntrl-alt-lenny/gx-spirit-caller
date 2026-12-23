/* func_020a2cbc: cache-flush + notify wrapper. Style A (2-step epilogue).
 *
 *     stmdb sp!, {r4, r5, r6, lr}
 *     mov   r6, r0
 *     mov   r4, r2
 *     add   r2, r6, #0x1f
 *     mov   r5, r1
 *     mov   r0, r4
 *     bic   r1, r2, #0x1f
 *     bl    DC_FlushRange
 *     bl    DC_WaitWriteBufferEmpty
 *     mov   r0, r4
 *     mov   r1, r6
 *     mov   r2, r5
 *     bl    MBi_SendMP
 *     ldmia sp!, {r4, r5, r6, lr}
 *     bx    lr
 */

extern void DC_FlushRange(int c, int roundedA);
extern void DC_WaitWriteBufferEmpty(void);
extern int MBi_SendMP(void *data, int size, int mask);

int func_020a2cbc(int a, int b, int c) {
    DC_FlushRange(c, (a + 0x1f) & ~0x1f);
    DC_WaitWriteBufferEmpty();
    return MBi_SendMP((void *)c, a, b);
}
