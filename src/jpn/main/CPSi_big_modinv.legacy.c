#include <nitro/cps_big.h>

extern void func_02094688(const void *src, void *dst, unsigned int size);
extern void CPSi_big_add(unsigned short *out, unsigned short *left, unsigned short *right,
        int capacity);
extern int CPSi_big_sign(unsigned short *arr, int idx);

void CPSi_big_modinv(unsigned short *out, unsigned short *a, unsigned short *b, int digits,
    unsigned short *work) {
    unsigned short *quotient = work + digits;
    unsigned short *dividend = quotient + digits;
    unsigned short *coefficient = dividend + digits;
    unsigned short *previous = coefficient + digits;
    unsigned short *temp = previous + digits;
    unsigned short *divisionWork = temp + digits;
    int bytes = digits * sizeof(*work);

    func_02094688(a, work, bytes);
    func_02094688(b, dividend, bytes);
    coefficient[0] = 1;
    while (CPSi_big_sign(work, digits) > 0) {
        CPSi_big_div(quotient, dividend, work, temp, digits, divisionWork);
        func_02094688(work, dividend, bytes);
        func_02094688(temp, work, bytes);
        CPSi_big_mult(temp, quotient, coefficient, digits);
        CPSi_big_sub(temp, previous, temp, digits);
        func_02094688(coefficient, previous, bytes);
        func_02094688(temp, coefficient, bytes);
    }
    CPSi_big_add(previous, previous, b, digits);
    CPSi_big_div(0, previous, b, out, digits, divisionWork);
}
