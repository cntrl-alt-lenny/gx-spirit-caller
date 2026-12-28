/* Checks the signature of the certificate just read against the root CA named as its issuer.
 * Returns 0 when all is well, else a reason (CPS_CERT_..., or 2 from validate_signature), with
 * CPS_CERT_BAD_DATE added or alone when the date is not valid. */
#include <nitro/cps_hash.h>

#include "../game/cps.h"

extern CpsSslPublicKey *get_rootCA(CpsSsl *ssl, const char *name);
extern int validate_signature(CpsSsl *ssl, CpsSslPublicKey *key);

u32 auth_cert(CpsSsl *ssl) {
    u32 flags;
    void *hash;
    CpsSslPublicKey *issuer;

    flags = ssl->dateValid != 0 ? 0 : CPS_CERT_BAD_DATE;
    if (ssl->keyOid == -1) {
        return flags | CPS_CERT_NO_KEY;
    }
    switch (ssl->signatureOid) {
    case CPS_OID_MD5_SIGNATURE:
        hash = &ssl->md5;
        CPSi_md5_init(hash);
        CPSi_md5_calc(hash, ssl->signedStart, ssl->signedEnd - ssl->signedStart);
        CPSi_md5_result(hash, ssl->digest);
        ssl->digestLength = CPS_MD5_SIZE;
        break;
    case CPS_OID_SHA1_SIGNATURE:
        hash = &ssl->sha1;
        CPSi_sha1_init(hash);
        CPSi_sha1_calc(hash, ssl->signedStart, ssl->signedEnd - ssl->signedStart);
        CPSi_sha1_result(hash, ssl->digest);
        ssl->digestLength = CPS_SHA1_SIZE;
        break;
    default:
        return flags | CPS_CERT_UNKNOWN_SIGNATURE;
    }
    issuer = get_rootCA(ssl, ssl->issuer);
    if (issuer == NULL) {
        return flags | CPS_CERT_UNKNOWN_CA;
    }
    return flags | validate_signature(ssl, issuer);
}
