/* NNSi_G2dSrtcInitControl: store-then-tail-call. *p = x; tail-call
 * NNSi_G2dSrtcSetInitialValue(p, x).
 *
 *     ldr ip, .L_0207f8d4
 *     str r1, [r0, #0x0]
 *     bx  ip
 *  .L_0207f8d4: .word NNSi_G2dSrtcSetInitialValue
 */

extern int NNSi_G2dSrtcSetInitialValue(int *p, int x);

int NNSi_G2dSrtcInitControl(int *p, int x) {
    *p = x;
    return NNSi_G2dSrtcSetInitialValue(p, x);
}
