/* func_0206b5d0: deref, call, deref. Returns *DArray_GetItem(p[1]).
 * sp3 signature.
 *
 *     stmdb sp!, {lr}
 *     sub   sp, sp, #0x4
 *     ldr   r0, [r0, #0x4]
 *     bl    DArray_GetItem
 *     ldr   r0, [r0, #0x0]
 *     add   sp, sp, #0x4
 *     ldmia sp!, {pc}
 */

extern void **DArray_GetItem(void *array, int index);

void *func_0206b5d0(void **p, int arg1) {
    return *DArray_GetItem(p[1], arg1);
}
