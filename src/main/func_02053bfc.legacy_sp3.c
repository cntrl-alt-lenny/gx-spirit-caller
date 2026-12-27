/* func_02053bfc: iterate index from count-1 down to 0, calling
 * DArray_DeleteItem(self, i) each time. mwcc 1.2/sp4 (fused pop{pc}, no
 * r3-spill push + sub sp,#4 -- this tier's signature).
 *
 *     stmdb  sp!, {r4, r5, lr}
 *     sub    sp, sp, #0x4
 *     mov    r5, r0
 *     bl     DArray_GetCount
 *     subs   r4, r0, #0x1
 *     addmi  sp, sp, #0x4
 *     ldmmiia sp!, {r4, r5, pc}
 *   .L_4a4:
 *     mov    r0, r5
 *     mov    r1, r4
 *     bl     DArray_DeleteItem
 *     subs   r4, r4, #0x1
 *     bpl    .L_4a4
 *     add    sp, sp, #0x4
 *     ldmia  sp!, {r4, r5, pc}
 */

extern int  DArray_GetCount(void *array);
extern void DArray_DeleteItem(void *self, int idx);

void func_02053bfc(void *self) {
    int i = DArray_GetCount(self) - 1;
    while (i >= 0) {
        DArray_DeleteItem(self, i);
        i--;
    }
}
