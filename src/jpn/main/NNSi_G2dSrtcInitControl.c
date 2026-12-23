/* NNSi_G2dSrtcInitControl: store-then-tail-call. *p = x; tail-call
 * NNSi_G2dSrtcSetInitialValue(p, x).
 */

extern int NNSi_G2dSrtcSetInitialValue(int *p, int x);

int NNSi_G2dSrtcInitControl(int *p, int x) {
    *p = x;
    return NNSi_G2dSrtcSetInitialValue(p, x);
}
