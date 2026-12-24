/* func_02036298: null-guarded 2-call helper. Style B with
 * predicated `ldmeqia` early-return.
 *
 *     stmdb sp!, {r3, lr}
 *     cmp   r0, #0x0
 *     ldmeqia sp!, {r3, pc}
 *     bl    func_0203624c
 *     bl    func_020362b0
 *     ldmia sp!, {r3, pc}
 */

extern void func_0203624c(int x, int);
extern void func_020362b0(void);

void func_02036298(int x, int arg1) {
    if (x == 0) return;
    func_0203624c(x, arg1);
    func_020362b0();
}
