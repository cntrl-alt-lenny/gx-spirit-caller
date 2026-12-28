/* Walks one DER item of an X.509 certificate and everything inside it, filling in `ssl`.
 * `mode` 0 keeps the public key as the server's; 2 takes only the public key, into issuerKey; any
 * other value keeps no key. `index` is the item's place in its sequence. Returns 1 on an error. */
#include <runtime/string.h>

#include "../game/cps.h"

extern int cert_item_len(u8 **pp);
extern void make_dn(char *dst, char *src, int n);
extern int parse_time(u8 *table, int kind);
extern int Runtime_GetStringLength(const char *s); /* the length of a string */
extern void *gCpsCertOids[6];           /* the object identifiers, indexed by CPS_OID_... */

int cert_item(CpsSsl *ssl, u8 **pp, int depth, int index, int mode) {
    unsigned int kind;
    int n;
    int tag;
    u8 *p;
    int i;
    u8 *value;
    u8 *s;
    u8 *end;

    p = *pp;
    tag = *p++;
    n = cert_item_len(&p);
    if (n < 0 || n > 2000) {
        return 1;
    }
    kind = tag & 0x1f;
    switch (kind) {
    case 2: /* INTEGER: inside a public key, the modulus and the exponent */
        if (ssl->pendingKeyOid) {
            if (index == 0) {
                while (*p == 0) {
                    n--;
                    p++;
                }
                if (mode != 0) {
                    if (mode == 2) {
                        ssl->issuerKey.modulusLength = n;
                        ssl->issuerKey.modulus = p;
                    }
                } else if (n <= (int)sizeof(ssl->modulus)) {
                    func_02094688(p, ssl->modulus, n);
                    ssl->modulusLength = n;
                }
            } else if (index == 1) {
                while (*p == 0) {
                    n--;
                    p++;
                }
                if (mode != 0) {
                    if (mode == 2) {
                        ssl->issuerKey.exponentLength = n;
                        ssl->issuerKey.exponent = p;
                    }
                } else if (n <= (int)sizeof(ssl->exponent)) {
                    func_02094688(p, ssl->exponent, n);
                    ssl->exponentLength = n;
                }
            }
        }
        p += n;
        break;
    case 3: /* BIT STRING: the signature, or the public key */
        if (depth == 1 && mode != 2) {
            ssl->signature = p + 1;
            ssl->signatureLength = n - 1;
        }
        if (ssl->pendingKeyOid) {
            p++;
            if (cert_item(ssl, &p, depth, 0, mode)) {
                return 1;
            }
            ssl->pendingKeyOid = 0;
        } else {
            p += n;
        }
        break;
    case 6: /* OBJECT IDENTIFIER */
        value = p;
        for (i = 0; i < 6; i++) {
            s = gCpsCertOids[i];
            if (memcmp(value, s, Runtime_GetStringLength((char *)s)) == 0) {
                switch (i) {
                case CPS_OID_KEY_1:
                case CPS_OID_KEY_2:
                    if (mode == 0) {
                        ssl->keyOid = i;
                    }
                    ssl->pendingKeyOid = i;
                    break;
                case CPS_OID_MD5_SIGNATURE:
                case CPS_OID_SHA1_SIGNATURE:
                    if (mode != 2) {
                        ssl->signatureOid = i;
                    }
                    break;
                case CPS_OID_COMMON_NAME:
                    if (mode != 2) {
                        ssl->pendingNameOid = i;
                    }
                    break;
                }
                break;
            }
        }
        p += n;
        break;
    case 12: /* the string types */
    case 19:
    case 20:
    case 22:
        if (mode != 2) {
            if (ssl->pastDates) {
                make_dn(ssl->subject, (char *)p, n);
                if (ssl->pendingNameOid == CPS_OID_COMMON_NAME &&
                    n <= (int)sizeof(ssl->commonName) - 1) {
                    func_02094688(p, ssl->commonName, n);
                    ssl->commonName[n] = 0;
                }
            } else {
                make_dn(ssl->issuer, (char *)p, n);
            }
        }
        ssl->pendingNameOid = 0;
        p += n;
        break;
    case 23: /* UTCTime and GeneralizedTime: first notBefore, then notAfter */
    case 24:
        if (mode != 2) {
            unsigned int value = parse_time(p, kind);

            if (index == 0) {
                if (ssl->date >= value) {
                    ssl->dateValid = 1;
                }
            } else {
                if (ssl->date > value) {
                    ssl->dateValid = 0;
                }
            }
        }
        p += n;
        ssl->pastDates = 1;
        break;
    case 16: /* SEQUENCE: the first one inside the certificate is the signed part */
        if (depth == 0 && index == 0 && mode != 2) {
            ssl->signedStart = p;
        }
        end = p + n;
        for (i = 0; p < end;) {
            int result = cert_item(ssl, &p, depth + 1, i, mode);

            i++;
            if (result) {
                return 1;
            }
        }
        if (depth == 1 && index == 0 && mode != 2) {
            ssl->signedEnd = p;
        }
        break;
    case 17: /* SET */
        end = p + n;
        while (p < end) {
            if (cert_item(ssl, &p, depth + 1, 0, mode)) {
                return 1;
            }
        }
        break;
    default:
        if (tag == 0xa0) { /* the tagged version number */
            end = p + n;
            while (p < end) {
                if (cert_item(ssl, &p, depth + 1, 0, mode)) {
                    return 1;
                }
            }
        } else {
            p += n;
        }
        break;
    }
    *pp = p;
    return 0;
}
