/* NNS_G2dInitImageProxy: fill 3 ints starting at `*r0` with -1 each.
 *
 * Loop emits `str r1, [r0, r2, lsl #2]` rather than auto-incrementing
 * the pointer — register-indexed store with shift.
 */

void NNS_G2dInitImageProxy(int *p) {
    int i;
    for (i = 0; i < 3; i++) {
        p[i] = -1;
    }
}
