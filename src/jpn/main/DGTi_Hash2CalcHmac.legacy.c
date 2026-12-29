#include "../game/digest_callbacks.h"

void DGTi_Hash2CalcHmac(unsigned char *out, const unsigned char *msg, int msglen,
    const unsigned char *key, int keylen, DigestCallbacks *desc) {
    unsigned char tmp[0x40];
    unsigned char ipad[0x40];
    unsigned char opad[0x40];
    int i;

    if (out == 0) {
        return;
    }
    if (msg == 0) {
        return;
    }
    if (msglen == 0) {
        return;
    }
    if (key == 0) {
        return;
    }
    if (keylen == 0) {
        return;
    }
    if (desc == 0) {
        return;
    }
    if (keylen > desc->prefix.blockSize) {
        desc->prefix.init(desc->prefix.ctx);
        desc->prefix.update(desc->prefix.ctx, key, keylen);
        desc->final(desc->prefix.ctx, tmp);
        keylen = desc->prefix.digestSize;
        key = tmp;
    }
    for (i = 0; i < keylen; i++) {
        ipad[i] = key[i] ^ 0x36;
    }
    for (; i < desc->prefix.blockSize; i++) {
        ipad[i] = 0x36;
    }
    desc->prefix.init(desc->prefix.ctx);
    desc->prefix.update(desc->prefix.ctx, ipad, desc->prefix.blockSize);
    desc->prefix.update(desc->prefix.ctx, msg, msglen);
    desc->final(desc->prefix.ctx, desc->prefix.digest);
    for (i = 0; i < keylen; i++) {
        opad[i] = key[i] ^ 0x5c;
    }
    for (; i < desc->prefix.blockSize; i++) {
        opad[i] = 0x5c;
    }
    desc->prefix.init(desc->prefix.ctx);
    desc->prefix.update(desc->prefix.ctx, opad, desc->prefix.blockSize);
    desc->prefix.update(desc->prefix.ctx, desc->prefix.digest, desc->prefix.digestSize);
    desc->final(desc->prefix.ctx, out);
}
