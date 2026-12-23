/* func_0206a8c0 -> route as func_0206a8c0.legacy_sp3.c (mwcc 1.2/sp4).
 * Skip-token loop: while still bytes remaining and current byte nonzero,
 * advance past two sub-tokens via func_0206b44c (negative return = error).
 * VERIFIED byte-exact under sp3, incl. the asymmetric adjust order
 * (n-=d;s+=d then s+=d;n-=d) and the final (*s==0)?1:0. */
extern int func_0206b44c(signed char *s, int n);

int func_0206a8c0(signed char *s, int n) {
    while (n > 0 && *s != 0) {
        int d = func_0206b44c(s, n);
        if (d < 0) return 0;
        n -= d; s += d;
        d = func_0206b44c(s, n);
        if (d < 0) return 0;
        s += d; n -= d;
    }
    if (n == 0) return 0;
    return *s == 0 ? 1 : 0;
}
