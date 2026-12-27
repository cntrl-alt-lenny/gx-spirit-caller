#include <nitro/cps_big.h>

extern void func_02094688(void *src, void *dst, int n);
extern void CPSi_big_add(unsigned short *out, unsigned short *left, unsigned short *right,
        int capacity);
extern int CPSi_big_sign(unsigned short *arr, int idx);

void CPSi_big_modinv(unsigned short *out, unsigned short *a, unsigned short *b, int n,
    unsigned short *work) {
    unsigned short *p1 = work + n;
    unsigned short *p2 = p1 + n;
    unsigned short *p3 = p2 + n;
    unsigned short *p4 = p3 + n;
    unsigned short *p5 = p4 + n;
    unsigned short *p6 = p5 + n;
    int bytes = n * 2;

    func_02094688(a, work, bytes);
    func_02094688(b, p2, bytes);
    *(unsigned short *)((char *)p2 + bytes) = 1;
    while (CPSi_big_sign(work, n) > 0) {
        CPSi_big_div(p1, p2, work, p5, n, p6);
        func_02094688(work, p2, bytes);
        func_02094688(p5, work, bytes);
        CPSi_big_mult(p5, p1, p3, n);
        CPSi_big_sub(p5, p4, p5, n);
        func_02094688(p3, p4, bytes);
        func_02094688(p5, p3, bytes);
    }
    CPSi_big_add(p4, p4, b, n);
    CPSi_big_div(0, p4, b, out, n, p6);
}
