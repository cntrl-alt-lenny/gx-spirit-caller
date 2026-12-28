/* Appends the SSL 3.0 MAC to a record, encrypts it in place and counts it. Returns the record's
 * new size. */
#include <nitro/cps_hash.h>
#include <nitro/mi.h>

#include "../game/cps.h"

extern void add1_be8(u8 *end);
extern void CPSi_rc4_crypt(u8 *ctx, u8 *data, int length);

int make_ciphertext(CpsSsl *ssl, u8 *record) {
    int length;
    u8 *end;
    u8 pad[0x30];

    length = (record[3] << 8) + record[4];
    end = record + SSL_RECORD_HEADER_SIZE + length;
    /* hash(secret, pad2, hash(secret, pad1, sequence, type, length, data)) */
    switch (ssl->cipherSuite) {
        case SSL_RSA_RC4_128_MD5: {
            CpsMd5 *hash = &ssl->md5;

            CPSi_md5_init(hash);
            CPSi_md5_calc(hash, ssl->at74.keys.writeMacSecret, CPS_MD5_SIZE);
            MI_CpuFill8(pad, 0x36, 0x30);
            CPSi_md5_calc(hash, pad, 0x30);
            CPSi_md5_calc(hash, ssl->writeSequence, sizeof(ssl->writeSequence));
            CPSi_md5_calc(hash, record, 1);
            CPSi_md5_calc(hash, record + 3, length + 2);
            CPSi_md5_result(hash, end);
            CPSi_md5_init(hash);
            CPSi_md5_calc(hash, ssl->at74.keys.writeMacSecret, CPS_MD5_SIZE);
            MI_CpuFill8(pad, 0x5c, 0x30);
            CPSi_md5_calc(hash, pad, 0x30);
            CPSi_md5_calc(hash, end, CPS_MD5_SIZE);
            CPSi_md5_result(hash, end);
            length += CPS_MD5_SIZE;
            break;
        }
        case SSL_RSA_RC4_128_SHA: {
            CpsSha1 *hash = &ssl->sha1;

            CPSi_sha1_init(hash);
            CPSi_sha1_calc(hash, ssl->at74.keys.writeMacSecret, CPS_SHA1_SIZE);
            MI_CpuFill8(pad, 0x36, 0x28);
            CPSi_sha1_calc(hash, pad, 0x28);
            CPSi_sha1_calc(hash, ssl->writeSequence, sizeof(ssl->writeSequence));
            CPSi_sha1_calc(hash, record, 1);
            CPSi_sha1_calc(hash, record + 3, length + 2);
            CPSi_sha1_result(hash, end);
            CPSi_sha1_init(hash);
            CPSi_sha1_calc(hash, ssl->at74.keys.writeMacSecret, CPS_SHA1_SIZE);
            MI_CpuFill8(pad, 0x5c, 0x28);
            CPSi_sha1_calc(hash, pad, 0x28);
            CPSi_sha1_calc(hash, end, CPS_SHA1_SIZE);
            CPSi_sha1_result(hash, end);
            length += CPS_SHA1_SIZE;
            break;
        }
    }
    record[3] = length >> 8;
    record[4] = length;
    CPSi_rc4_crypt((u8 *)&ssl->writeCipher, record + SSL_RECORD_HEADER_SIZE, length);
    add1_be8(ssl->writeSequence + sizeof(ssl->writeSequence));
    return length + SSL_RECORD_HEADER_SIZE;
}
