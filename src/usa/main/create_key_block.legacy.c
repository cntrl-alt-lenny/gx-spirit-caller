/* Makes the SSL 3.0 key block from the master secret and both random values, points the MAC
 * secrets and keys into it and starts both RC4 streams. */
#include <nitro/cps_hash.h>

#include "../game/cps.h"

extern void CPSi_rc4_init(u8 *ctx, u8 *key, int length);

void create_key_block(CpsSsl *ssl) {
    int macSize, keySize, ivSize;
    int total;
    int i, j;
    u8 buf[1 + CPS_SHA1_SIZE]; /* the label letter, then the SHA-1 digest */
    void *hash;

    switch (ssl->cipherSuite) {
    case SSL_RSA_RC4_128_MD5:
        macSize = CPS_MD5_SIZE;
        keySize = CPS_RC4_KEY_SIZE;
        ivSize = 0;
        break;
    case SSL_RSA_RC4_128_SHA:
        macSize = CPS_SHA1_SIZE;
        keySize = CPS_RC4_KEY_SIZE;
        ivSize = 0;
        break;
    }
    total = (macSize + keySize + ivSize) * 2;
    for (i = 0; i * CPS_MD5_SIZE < total; i++) {
        hash = &ssl->sha1;
        CPSi_sha1_init(hash);
        /* "A", "BB", "CCC" ... */
        buf[0] = i + 'A';
        for (j = 0; j < i + 1; j++) {
            CPSi_sha1_calc(hash, buf, 1);
        }
        CPSi_sha1_calc(hash, ssl->masterSecret, CPS_SSL_SECRET_SIZE);
        CPSi_sha1_calc(hash, ssl->serverRandom, CPS_SSL_RANDOM_SIZE);
        CPSi_sha1_calc(hash, ssl->clientRandom, CPS_SSL_RANDOM_SIZE);
        CPSi_sha1_result(hash, buf + 1);
        hash = &ssl->md5;
        CPSi_md5_init(hash);
        CPSi_md5_calc(hash, ssl->masterSecret, CPS_SSL_SECRET_SIZE);
        CPSi_md5_calc(hash, buf + 1, CPS_SHA1_SIZE);
        CPSi_md5_result(hash, ssl->at74.keyBlock + i * CPS_MD5_SIZE);
    }
    /* two MAC secrets, then two keys, each time the client's first */
    if (ssl->isServer) {
        ssl->readMacSecret = ssl->at74.keyBlock;
        ssl->readKey = ssl->readMacSecret + macSize * 2;
        ssl->at74.keys.writeMacSecret = ssl->at74.keyBlock + macSize;
        ssl->at74.keys.writeKey = ssl->at74.keys.writeMacSecret + macSize + keySize;
    } else {
        ssl->at74.keys.writeMacSecret = ssl->at74.keyBlock;
        ssl->at74.keys.writeKey = ssl->at74.keys.writeMacSecret + macSize * 2;
        ssl->readMacSecret = ssl->at74.keyBlock + macSize;
        ssl->readKey = ssl->readMacSecret + macSize + keySize;
    }
    CPSi_rc4_init((u8 *)&ssl->readCipher, ssl->readKey, CPS_RC4_KEY_SIZE);
    CPSi_rc4_init((u8 *)&ssl->writeCipher, ssl->at74.keys.writeKey, CPS_RC4_KEY_SIZE);
}
