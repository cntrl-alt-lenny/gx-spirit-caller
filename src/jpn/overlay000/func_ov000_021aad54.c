/* Orig shape (32 B, 8 ARM insns):
 *
 *     push  {r4, lr}
 *     mov   r1, #4                    ; helper1 arg1 = 4
 *     mov   r2, #0                    ; helper1 arg2 = 0
 *     bl    func_02006bf0             ; helper1(x, 4, 0)
 *     mov   r4, r0                    ; save helper1 return in r4 (callee-saved)
 *     bl    NNS_G3dResDefaultSetup             ; helper2()
 *     mov   r0, r4                    ; r0 = helper1's saved return
 *     pop   {r4, pc}
 */

extern int func_02006bf0(int x, int arg1, int arg2);
extern void NNS_G3dResDefaultSetup(void);

int func_ov000_021aad54(int x) {
    int n = func_02006bf0(x, 4, 0);
    NNS_G3dResDefaultSetup();
    return n;
}
