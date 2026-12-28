/* Checks a certificate's signature with the issuer's RSA public key: decrypted, it must be 0, 1,
 * bytes of 0xff, 0, then the tag of a DER sequence, and its last bytes must be our digest. The
 * sequence itself is not read. Returns 0 or CPS_CERT_BAD_SIGNATURE. */
#include <runtime/string.h>

#include "../game/cps.h"

#define DER_SEQUENCE 0x30

extern void CPSi_big_from_char(unsigned short *out, unsigned char *in, int length, int capacity);
extern void CPSi_big_power(unsigned short *out, unsigned short *base, unsigned short *exp, int n,
    unsigned short *mod);
extern void CPSi_char_from_big(unsigned char *dst, unsigned short *src, int n, int capacity);
extern int enter_computebound(void);
extern void exit_computebound(int id);

int validate_signature(CpsSsl *ssl, CpsSslPublicKey *key) {
    int i, priority, digits, first;
    u16 *exponent, *modulus, *result;
    u8 *block;

    if (!ssl->signature || !ssl->signatureLength || !key->exponent || !key->exponentLength ||
        !key->modulus || !key->modulusLength) {
        return CPS_CERT_BAD_SIGNATURE;
    }
    /* Four long numbers of `digits` 16-bit digits. */
    digits = (key->modulusLength << 1) / 2;
    result = gCpsAlloc(digits * 8);
    if (!result) {
        return CPS_CERT_BAD_SIGNATURE;
    }
    block = (u8 *)(result + digits);
    exponent = (u16 *)block + digits;
    modulus = exponent + digits;
    CPSi_big_from_char((u16 *)block, ssl->signature, ssl->signatureLength, digits);
    CPSi_big_from_char(exponent, key->exponent, key->exponentLength, digits);
    CPSi_big_from_char(modulus, key->modulus, key->modulusLength, digits);
    priority = enter_computebound();
    CPSi_big_power(result, (u16 *)block, exponent, digits, modulus);
    exit_computebound(priority);
    CPSi_char_from_big(block, result, key->modulusLength, digits);
    first = block[0];
    digits = 0; /* from here on the value to return */
    if (first != 0 || block[1] != 1) {
        digits = CPS_CERT_BAD_SIGNATURE;
    } else {
        i = 2;
        while (i < key->modulusLength) {
            if (block[i] != 0xff) {
                break;
            }
            i++;
        }
        if (i + 1 >= key->modulusLength || block[i] != 0 || block[i + 1] != DER_SEQUENCE ||
            memcmp(ssl->digest, block + key->modulusLength - ssl->digestLength,
                   ssl->digestLength)) {
            digits = CPS_CERT_BAD_SIGNATURE;
        }
    }
    gCpsFree(result);
    return digits;
}
