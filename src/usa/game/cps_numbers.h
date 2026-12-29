#ifndef GAME_CPS_NUMBERS_H_
#define GAME_CPS_NUMBERS_H_

/* Convert and operate on multiword values used by the network code. */

extern void CPSi_big_add(unsigned short *out, unsigned short *left, unsigned short *right,
    int capacity);
extern void CPSi_big_add_part(unsigned short *arr, unsigned int carry, int i, int count);
extern void CPSi_big_add_small(unsigned short *out, unsigned short *in, unsigned int carry,
    int count);
extern int CPSi_big_compare(unsigned short *left, unsigned short *right, int n);
extern void CPSi_big_from_char(unsigned short *out, unsigned char *in, int length, int capacity);
extern void CPSi_big_modinv(unsigned short *out, unsigned short *a, unsigned short *b, int digits,
    unsigned short *work);
extern void CPSi_big_montmult(unsigned short *a, unsigned short *b, unsigned short *c, int n,
    int k, unsigned short *d, unsigned short *e, unsigned short *f, unsigned short *g);
extern void CPSi_big_montpower(unsigned short *out, unsigned short *base, unsigned short *exponent,
    int n, unsigned short *modulus);
extern void CPSi_big_mult_small(unsigned short *out, unsigned short *in, unsigned int multiplier,
    int capacity);
extern void CPSi_big_negate(unsigned short *p, int n);
extern void CPSi_big_power(unsigned short *out, unsigned short *base, unsigned short *exp, int n,
    unsigned short *mod);
extern int CPSi_big_sign(unsigned short *arr, int idx);
extern void CPSi_big_sqr(unsigned short *out, unsigned short *in, int capacity);
extern void CPSi_big_subsmall(unsigned short *out, unsigned short *in, unsigned int borrow,
    int count);
extern void CPSi_char_from_big(unsigned char *dst, unsigned short *src, int n, int capacity);

#endif /* GAME_CPS_NUMBERS_H_ */
