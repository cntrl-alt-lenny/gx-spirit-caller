/* NNSi_G2dSrtcInitControl: store-then-tail-call. *p = x; tail-call
 * NNSi_G2dSrtcSetInitialValue(p, x).
 */

extern void NNSi_G2dSrtcSetInitialValue(int *p);

void NNSi_G2dSrtcInitControl(int *p, int x) {
    *p = x;
    NNSi_G2dSrtcSetInitialValue(p);
}
