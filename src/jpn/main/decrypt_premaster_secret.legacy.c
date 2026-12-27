#include <nitro/cps_big.h>

extern void *(*gCpsAlloc)(int);
extern void (*gCpsFree)(void *);
extern void exit_computebound(int id);
extern int enter_computebound(void);
extern void CPSi_char_from_big(unsigned char *dst, unsigned short *src, int length, int capacity);
extern void CPSi_big_from_char(unsigned short *out, unsigned char *in, int length, int capacity);
extern void CPSi_big_montpower(unsigned short *out, unsigned short *a, unsigned short *exponent,
    int n, unsigned short *mod);
extern void CPSi_big_negate(unsigned short *p, int n);
extern void CPSi_big_add(unsigned short *out, unsigned short *left, unsigned short *right,
        int capacity);
extern int CPSi_big_sign(unsigned short *arr, int idx);

typedef struct {
    int length;
    unsigned char *value;
    int p_len;
    unsigned char *p;
    int q_len;
    unsigned char *q;
    int dp_len;
    unsigned char *dp;
    int dq_len;
    unsigned char *dq;
    int qi_len;
    unsigned char *qi;
} Key;

void decrypt_premaster_secret(unsigned char *out, unsigned char *in, Key *key) {
    int n, saved;
    unsigned short *a, *b, *c, *d, *e, *f, *g, *h;

    if (key == 0) {
        return;
    }
    if (key->length == 0) {
        return;
    }
    n = (key->length << 1) / 2 + 1;
    a = gCpsAlloc(n * 20);
    if (a == 0) {
        return;
    }
    b = a + n;
    c = b + n;
    d = c + n;
    e = d + n;
    f = e + n;
    g = f + n;
    h = g + n;
    CPSi_big_from_char(a, in, key->length, n);
    CPSi_big_from_char(b, key->dp, key->dp_len, n);
    CPSi_big_from_char(f, key->p, key->p_len, n);
    saved = enter_computebound();
    CPSi_big_montpower(d, a, b, n, f);
    CPSi_big_from_char(b, key->dq, key->dq_len, n);
    CPSi_big_from_char(f, key->q, key->q_len, n);
    CPSi_big_montpower(e, a, b, n, f);
    exit_computebound(saved);
    CPSi_big_sub(a, d, e, n);
    CPSi_big_from_char(b, key->qi, key->qi_len, n);
    CPSi_big_mult(c, a, b, n);
    CPSi_big_from_char(b, key->q, key->q_len, n);
    CPSi_big_mult(a, c, b, n);
    CPSi_big_add(c, a, e, n);
    CPSi_big_from_char(b, key->value, key->length, n);
    if (CPSi_big_sign(c, n) < 0) {
        CPSi_big_negate(c, n);
        CPSi_big_div(0, c, b, g, n, h);
        CPSi_big_sub(g, b, g, n);
    } else {
        CPSi_big_div(0, c, b, g, n, h);
    }
    CPSi_char_from_big(out, g, 0x30, n);
    gCpsFree(a);
}
