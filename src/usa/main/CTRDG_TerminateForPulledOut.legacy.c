/* CTRDG_TerminateForPulledOut: 2-call helper with constant arg. sp3 signature.
 *
 *     stmdb sp!, {lr}
 *     sub   sp, sp, #0x4
 *     mov   r0, #0x2
 *     bl    func_020a5d10
 *     bl    func_02093b08
 *     add   sp, sp, #0x4
 *     ldmia sp!, {lr}
 *     bx    lr
 */

extern void func_020a5d10(int x);
extern void func_02093b08(void);

void CTRDG_TerminateForPulledOut(void) {
    func_020a5d10(2);
    func_02093b08();
}
