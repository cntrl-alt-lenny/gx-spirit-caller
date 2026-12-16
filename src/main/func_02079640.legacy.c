extern int func_02079e20(short *arr, int n);
extern void func_020945f4(void *dst, int value, int n);
extern void func_02094688(void *src, void *dst, int n);
extern signed char *func_020a7388(signed char *dst, signed char *src, int n);
/* The three leading-limb helpers return both r0 and r1 to this caller. */
extern unsigned long long func_02078ebc(unsigned short *p);
extern unsigned long long func_02078ec8(unsigned short *p);
extern unsigned long long func_02078ed8(unsigned short *p);
extern unsigned long long func_02078eec(unsigned short *p);
extern unsigned long long func_020b3808(unsigned long long a, unsigned long long b);
extern void func_02079984(unsigned short *out, unsigned short *in, unsigned int multiplier, int capacity);
extern int func_02079b0c(unsigned short *a, unsigned short *b, int n);
extern void func_02079bbc(unsigned short *out, unsigned short *a, unsigned short *b, int capacity);

void func_02079640(unsigned short *quot, unsigned short *num, unsigned short *den, unsigned short *rem, int n, unsigned short *buf)
{
    unsigned long long dtop;
    int nlen, dlen, pos;
    unsigned int q;
    unsigned short *work;
    unsigned short *r;
    unsigned short *t;

    work = buf;
    r = work + n;
    t = r + n;

    func_020945f4(r, 0, n * 4);
    nlen = func_02079e20((short *)num, n);
    dlen = func_02079e20((short *)den, n);
    if (nlen > 0 && dlen > 0) {
        pos = n - nlen + dlen - 1;
        if (pos >= n) {
            func_02094688(num, t, n * 2);
        } else {
            func_02094688(num, r + pos, nlen * 2);
            if (dlen > 2) {
                dtop = func_02078ed8(den + dlen - 1);
            } else if (dlen > 1) {
                dtop = func_02078ec8(den + dlen - 1);
            } else {
                dtop = func_02078ebc(den + dlen - 1);
            }
            while (pos < n) {
                func_020a7388((signed char *)(r + 1), (signed char *)r, (n * 2 - 1) * 2);
                q = func_020b3808(func_02078eec(t + dlen), dtop);
                if (q > 0xffff) q = 0xffff;
                for (;;) {
                    func_02079984(work, den, (unsigned short)q, n);
                    if (func_02079b0c(t, work, n) >= 0) break;
                    q--;
                }
                func_02079bbc(t, t, work, n);
                r[0] = q;
                pos++;
            }
        }
    }
    if (quot) func_02094688(r, quot, n * 2);
    if (rem) func_02094688(t, rem, n * 2);
}
