/* func_02036298: null-guarded 2-call helper. Style B with
 * predicated `ldmeqia` early-return.
 *
 *     stmdb sp!, {r3, lr}
 *     cmp   r0, #0x0
 *     ldmeqia sp!, {r3, pc}
 *     bl    Sound_StopLinkedEntries
 *     bl    func_020362b0
 *     ldmia sp!, {r3, pc}
 */

extern void Sound_StopLinkedEntries(int x, int);
extern void func_020362b0(void);

void func_02036298(int x, int arg1) {
    if (x == 0) return;
    Sound_StopLinkedEntries(x, arg1);
    func_020362b0();
}
