#include "../game/digest_tables.h"

extern void DGTi_Hash2CalcHmac(unsigned char *out, const unsigned char *msg, int msglen,
    const unsigned char *key, int keylen, DigestCallbacks *desc);

void DGT_Hash2CalcHmac(unsigned char *output, const unsigned char *data, int size,
    const unsigned char *key, int keySize) {
    unsigned char small[0x14];
    DigestCallbacks desc;
    union {
        Sha1Ctx state;
        unsigned char storage[0x68];
    } work;

    /* The original reads seven words from the six-word prefix. The extra word is
     * gRtcDaysBeforeMonth[0], overwritten by final below. A byte copy reorders loads. */
    desc = *(DigestCallbacks *)gDgtHash2HmacTemplate;
    desc.prefix.ctx = &work.state;
    desc.prefix.digest = small;
    desc.prefix.init = DGT_Hash2Reset;
    desc.prefix.update = DGT_Hash2SetSource;
    desc.final = DGT_Hash2GetDigest;
    DGTi_Hash2CalcHmac(output, data, size, key, keySize, &desc);
}
