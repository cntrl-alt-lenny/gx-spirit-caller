/* func_02079b8c: complement n halfwords in place, then add one (carry 1)
 * over the same n halfwords with func_02079bd8 (two's complement negate). */
extern void func_02079bd8(unsigned short *out, unsigned short *in, unsigned int carry, int count);

void func_02079b8c(unsigned short *p, int n) {
    int i;
    for (i = 0; i < n; i++) {
        p[i] = ~p[i];
    }
    func_02079bd8(p, p, 1, n);
}
