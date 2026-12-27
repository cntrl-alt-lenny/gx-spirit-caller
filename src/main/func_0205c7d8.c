/* func_0205c7d8: invoke field, then clear it. Style B.
 *
 *     stmdb sp!, {r4, lr}
 *     mov   r4, r0
 *     ldr   r0, [r4, #0x0]
 *     bl    GsMem_Free
 *     mov   r0, #0x0
 *     str   r0, [r4, #0x0]
 *     ldmia sp!, {r4, pc}
 */

extern void GsMem_Free(void *block);

void func_0205c7d8(void **p) {
    GsMem_Free(*p);
    *p = 0;
}
