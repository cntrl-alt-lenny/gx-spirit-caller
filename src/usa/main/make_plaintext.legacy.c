/* Decrypts a record in place, checks its SSL 3.0 MAC and counts it. A wrong MAC sets the state to
 * CPS_SSL_FAILED. Returns the record's size without the MAC. */
#include <nitro/cps_hash.h>
#include <nitro/mi.h>
#include <runtime/string.h>

#include "../game/cps.h"

extern int decrypt(char *ssl, int data, int length);
extern void add1_be8(u8 *end);

int make_plaintext(CpsSsl *ssl, u8 *record) {
    u8 digest[CPS_SHA1_SIZE];
    u8 pad[0x30];
    int len;
    int size;

    len = decrypt((char *)ssl, (int)(record + SSL_RECORD_HEADER_SIZE),
        (record[3] << 8) + record[4]);
    switch (ssl->cipherSuite) {
        case SSL_RSA_RC4_128_MD5: {
            CpsMd5 *hash;

            len -= CPS_MD5_SIZE;
            record[3] = len >> 8;
            record[4] = len;
            hash = &ssl->md5;
            CPSi_md5_init(hash);
            CPSi_md5_calc(hash, ssl->readMacSecret, CPS_MD5_SIZE);
            MI_CpuFill8(pad, 0x36, 0x30);
            CPSi_md5_calc(hash, pad, 0x30);
            CPSi_md5_calc(hash, ssl->readSequence, sizeof(ssl->readSequence));
            CPSi_md5_calc(hash, record, 1);
            CPSi_md5_calc(hash, record + 3, len + 2);
            CPSi_md5_result(hash, digest);
            CPSi_md5_init(hash);
            CPSi_md5_calc(hash, ssl->readMacSecret, CPS_MD5_SIZE);
            MI_CpuFill8(pad, 0x5c, 0x30);
            CPSi_md5_calc(hash, pad, 0x30);
            CPSi_md5_calc(hash, digest, CPS_MD5_SIZE);
            CPSi_md5_result(hash, digest);
            size = CPS_MD5_SIZE;
            break;
        }
        case SSL_RSA_RC4_128_SHA: {
            CpsSha1 *hash;

            len -= CPS_SHA1_SIZE;
            record[3] = len >> 8;
            record[4] = len;
            hash = &ssl->sha1;
            CPSi_sha1_init(hash);
            CPSi_sha1_calc(hash, ssl->readMacSecret, CPS_SHA1_SIZE);
            MI_CpuFill8(pad, 0x36, 0x28);
            CPSi_sha1_calc(hash, pad, 0x28);
            CPSi_sha1_calc(hash, ssl->readSequence, sizeof(ssl->readSequence));
            CPSi_sha1_calc(hash, record, 1);
            CPSi_sha1_calc(hash, record + 3, len + 2);
            CPSi_sha1_result(hash, digest);
            CPSi_sha1_init(hash);
            CPSi_sha1_calc(hash, ssl->readMacSecret, CPS_SHA1_SIZE);
            MI_CpuFill8(pad, 0x5c, 0x28);
            CPSi_sha1_calc(hash, pad, 0x28);
            CPSi_sha1_calc(hash, digest, CPS_SHA1_SIZE);
            CPSi_sha1_result(hash, digest);
            size = CPS_SHA1_SIZE;
            break;
        }
    }
    if (memcmp(record + SSL_RECORD_HEADER_SIZE + len, digest, size) != 0) {
        ssl->state = CPS_SSL_FAILED;
    }
    add1_be8(ssl->readSequence + sizeof(ssl->readSequence));
    return len + SSL_RECORD_HEADER_SIZE;
}
