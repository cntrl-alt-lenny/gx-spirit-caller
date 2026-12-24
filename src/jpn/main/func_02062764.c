/* func_02062764: 2-call helper passing the same arg to both
 * (using r4 to preserve across the first call). Style B.
 *
 *     stmdb sp!, {r4, lr}
 *     mov   r4, r0
 *     bl    func_020624bc
 *     mov   r0, r4
 *     bl    func_02064a2c
 *     ldmia sp!, {r4, pc}
 */

extern void func_020624bc(int x);
extern void func_02064a2c(int x);

void func_02062764(int x) {
    func_020624bc(x);
    func_02064a2c(x);
}
