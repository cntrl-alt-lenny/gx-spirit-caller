#include "../game/digest_tables.h"

#include "../game/digest_callbacks.h"

extern void DGTi_Hash2CalcHmac(unsigned char *out, const unsigned char *msg, int msglen,
    const unsigned char *key, int keylen, DigestCallbacks *desc);

void DGT_Hash2CalcHmac(unsigned char *output, const unsigned char *data, int size,
    const unsigned char *key, int keySize) {
    unsigned char small[0x14];
    DigestCallbacks desc;
    char large[0x68];
    /* The original copies a full descriptor across the six-word label. */
    desc = *(DigestCallbacks *)gDgtHash2HmacTemplate;
    desc.ctx = (Sha1Ctx *)large;
    desc.digest = small;
    desc.init = DGT_Hash2Reset;
    desc.update = DGT_Hash2SetSource;
    desc.final = DGT_Hash2GetDigest;
    DGTi_Hash2CalcHmac(output, data, size, key, keySize, &desc);
}
