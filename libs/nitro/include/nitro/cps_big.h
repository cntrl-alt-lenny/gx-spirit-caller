/* nitro/cps_big.h: long numbers, 16 bits a digit, lowest first.
 *
 * From our own matched code. Plain C types, because our files define u32 in two ways. `void *` is an
 * object whose type our files do not share yet. */
#ifndef NITRO_CPS_BIG_H_
#define NITRO_CPS_BIG_H_

#ifdef __cplusplus
extern "C" {
#endif

void CPSi_big_mult(void *product, unsigned short *a, unsigned short *b, int digits);
void CPSi_big_sub(unsigned short *result, unsigned short *a, unsigned short *b, int digits);
void CPSi_big_div(unsigned short *quotient, unsigned short *a, unsigned short *b, unsigned short *rest, int digits, unsigned short *work);

#ifdef __cplusplus
}
#endif

#endif
