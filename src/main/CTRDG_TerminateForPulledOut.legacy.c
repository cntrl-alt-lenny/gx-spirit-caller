/* CTRDG_TerminateForPulledOut: 2-call helper with constant arg. sp3 signature.
 *
 *     stmdb sp!, {lr}
 *     sub   sp, sp, #0x4
 *     mov   r0, #0x2
 *     bl    func_020a5e04
 *     bl    func_02093bfc
 *     add   sp, sp, #0x4
 *     ldmia sp!, {lr}
 *     bx    lr
 */

extern void func_020a5e04(int x);
extern void func_02093bfc(void);

void CTRDG_TerminateForPulledOut(void) {
    func_020a5e04(2);
    func_02093bfc();
}
