/* func_0207f428: run the transfer step selected by mode (0, 1 or 2) over
 * (h->fc, a1, h->f8), then copy h's header to out and call func_0207f768. */
typedef struct {
    int f0;
    int f4;
    int f8;
    void *fc;
} Hdr;
typedef struct {
    int f0;
    int f4;
} Out;
extern void func_0209281c(void *p, int n);
extern void func_0209002c(void);
extern void func_0208ffb8(void *p, int a, int n);
extern void func_0208ff60(void);
extern void func_0208f370(void);
extern void func_0208f2fc(void *p, int a, int n);
extern void func_0208f2a4(void);
extern void func_0208fe34(void *p, int a, int n);
extern void func_0208f19c(void);
extern void func_0208f128(void *p, int a, int n);
extern void func_0208f0dc(void);
extern void func_0208fdcc(void *p, int a, int n);
extern void func_0207f768(Out *out, int mode, int a);

void func_0207f428(Hdr *h, int a1, int mode, Out *out) {
    void *p = h->fc;
    int n = h->f8;

    func_0209281c(p, n);
    switch (mode) {
    case 1:
        if (h->f4 != 0) {
            func_0208f370();
            func_0208f2fc(p, a1, n);
            func_0208f2a4();
        } else {
            func_0208fe34(p, a1, n);
        }
        break;
    case 2:
        if (h->f4 != 0) {
            func_0208f19c();
            func_0208f128(p, a1, n);
            func_0208f0dc();
        } else {
            func_0208fdcc(p, a1, n);
        }
        break;
    case 0:
        func_0209002c();
        func_0208ffb8(p, a1, n);
        func_0208ff60();
        break;
    }
    out->f0 = h->f0;
    out->f4 = h->f4;
    func_0207f768(out, mode, a1);
}
