/* The certificate reader measures the identifier up to the first zero. */
#include "../../game/cert_oids.h"

unsigned char gCpsOidPublicKey2[8] = "\x55\x08\x01\x01";
unsigned char gCpsCertOidKey1[12] = "\x2a\x86\x48\x86\xf7\x0d\x01\x01\x01";
unsigned char gCpsMd5SignatureOid[12] = "\x2a\x86\x48\x86\xf7\x0d\x01\x01\x04";
unsigned char gCpsOidSha1Signature[12] = "\x2a\x86\x48\x86\xf7\x0d\x01\x01\x05";
