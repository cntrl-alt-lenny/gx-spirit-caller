/* func_02036248: null-guarded 2-call helper. Style B with
 * predicated `ldmeqia` early-return.
 *
 *     stmdb sp!, {r3, lr}
 *     cmp   r0, #0x0
 *     ldmeqia sp!, {r3, pc}
 *     bl    Sound_StopLinkedEntries
 *     bl    func_02036260
 *     ldmia sp!, {r3, pc}
 */

extern void Sound_StopLinkedEntries(int x, int);
extern void func_02036260(void);

void func_02036248(int x, int arg1) {
    if (x == 0) return;
    Sound_StopLinkedEntries(x, arg1);
    func_02036260();
}
