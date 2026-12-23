/* func_ov010_021b2ddc: 2-call composition feeding result of 1st
 * into 2nd as r1, with r0=0 and r2=0x800 fixed. Style B.
 *
 *     stmdb sp!, {r3, lr}
 *     bl    func_ov010_021b2b80
 *     mov   r1, r0
 *     mov   r0, #0x0
 *     mov   r2, #0x800
 *     bl    MIi_CpuClear16
 *     ldmia sp!, {r3, pc}
 */

extern int func_ov010_021b2b80(int x);
extern int MIi_CpuClear16(int a, int b, int c);

int func_ov010_021b2ddc(int x) {
    return MIi_CpuClear16(0, func_ov010_021b2b80(x), 0x800);
}
