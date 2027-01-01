#include "game/cps_numbers.h"
#include "game/secure_session.h"
#include <nitro/cps_big.h>

#include "game/cps.h"
extern void exit_computebound(int id);
extern int enter_computebound(void);

/* Decrypts the 48 bytes of secret that the client sent, with our private RSA key. It works modulo p
 * and modulo q and joins the two: q * ((modP - modQ) * qInverse) + modQ. Each number has n digits of
 * 16 bits. `out` stays as it is if there is no key or no memory. */
void decrypt_premaster_secret(unsigned char *out, unsigned char *in, CpsSslPrivateKey *key) {
    int n, saved;
    unsigned short *value, *factor, *sum, *modP, *modQ, *prime, *rest, *scratch;

    if (key == 0) {
        return;
    }
    if (key->modulusLength == 0) {
        return;
    }
    n = (key->modulusLength << 1) / 2 + 1;
    value = gCpsAlloc(n * 20);
    if (value == 0) {
        return;
    }
    factor = value + n;
    sum = factor + n;
    modP = sum + n;
    modQ = modP + n;
    prime = modQ + n;
    rest = prime + n;
    scratch = rest + n;
    CPSi_big_from_char(value, in, key->modulusLength, n);
    CPSi_big_from_char(factor, key->dp, key->dpLength, n);
    CPSi_big_from_char(prime, key->p, key->pLength, n);
    saved = enter_computebound();
    CPSi_big_montpower(modP, value, factor, n, prime);
    CPSi_big_from_char(factor, key->dq, key->dqLength, n);
    CPSi_big_from_char(prime, key->q, key->qLength, n);
    CPSi_big_montpower(modQ, value, factor, n, prime);
    exit_computebound(saved);
    CPSi_big_sub(value, modP, modQ, n);
    CPSi_big_from_char(factor, key->qInverse, key->qInverseLength, n);
    CPSi_big_mult(sum, value, factor, n);
    CPSi_big_from_char(factor, key->q, key->qLength, n);
    CPSi_big_mult(value, sum, factor, n);
    CPSi_big_add(sum, value, modQ, n);
    CPSi_big_from_char(factor, key->modulus, key->modulusLength, n);
    if (CPSi_big_sign(sum, n) < 0) {
        CPSi_big_negate(sum, n);
        CPSi_big_div(0, sum, factor, rest, n, scratch);
        CPSi_big_sub(rest, factor, rest, n);
    } else {
        CPSi_big_div(0, sum, factor, rest, n, scratch);
    }
    CPSi_char_from_big(out, rest, 48, n);
    gCpsFree(value);
}
