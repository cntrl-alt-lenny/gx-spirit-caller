/* CPSi_big_negate: complement n halfwords in place, then add one (carry 1)
 * over the same n halfwords with CPSi_big_add_small (two's complement negate). */
extern void CPSi_big_add_small(unsigned short *out, unsigned short *in, unsigned int carry,
    int count);

void CPSi_big_negate(unsigned short *p, int n) {
    int i;

    for (i = 0; i < n; i++) {
        p[i] = ~p[i];
    }
    CPSi_big_add_small(p, p, 1, n);
}
