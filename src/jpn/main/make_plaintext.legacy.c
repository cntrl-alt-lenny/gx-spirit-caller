#include <nitro/cps_hash.h>
#include <nitro/mi.h>
#include <runtime/string.h>

typedef unsigned char u8;
typedef struct {
    u8 pad[0x10];
    unsigned int lo, hi;
    u8 buf[64];
} MD5Ctx;

typedef struct {
    u8 pad[0x14];
    unsigned int hi, lo;
    u8 buf[64];
} SHA1Ctx;

extern int decrypt(char *p, int b, int c);
extern void add1_be8(unsigned char *p);

int make_plaintext(char *ctx, u8 *packet) {
    u8 digest[0x14];
    u8 pad[0x30];
    int len;
    int size;

    len = decrypt(ctx, (int)(packet + 5), (packet[3] << 8) + packet[4]);
    switch (*(unsigned short *)(ctx + 0x32)) {
        case 4: {
            MD5Ctx *hash;

            len -= 0x10;
            packet[3] = len >> 8;
            packet[4] = len;
            hash = (MD5Ctx *)(ctx + 0x3fc);
            CPSi_md5_init((unsigned int *)hash);
            CPSi_md5_calc(hash, *(u8 **)(ctx + 0x1d4), 0x10);
            MI_CpuFill8(pad, 0x36, 0x30);
            CPSi_md5_calc(hash, pad, 0x30);
            CPSi_md5_calc(hash, (u8 *)ctx + 0x2e4, 8);
            CPSi_md5_calc(hash, packet, 1);
            CPSi_md5_calc(hash, packet + 3, len + 2);
            CPSi_md5_result((char *)hash, (char *)digest);
            CPSi_md5_init((unsigned int *)hash);
            CPSi_md5_calc(hash, *(u8 **)(ctx + 0x1d4), 0x10);
            MI_CpuFill8(pad, 0x5c, 0x30);
            CPSi_md5_calc(hash, pad, 0x30);
            CPSi_md5_calc(hash, digest, 0x10);
            CPSi_md5_result((char *)hash, (char *)digest);
            size = 0x10;
            break;
        }
        case 5: {
            SHA1Ctx *hash;

            len -= 0x14;
            packet[3] = len >> 8;
            packet[4] = len;
            hash = (SHA1Ctx *)(ctx + 0x348);
            CPSi_sha1_init((unsigned int *)hash);
            CPSi_sha1_calc(hash, *(u8 **)(ctx + 0x1d4), 0x14);
            MI_CpuFill8(pad, 0x36, 0x28);
            CPSi_sha1_calc(hash, pad, 0x28);
            CPSi_sha1_calc(hash, (u8 *)ctx + 0x2e4, 8);
            CPSi_sha1_calc(hash, packet, 1);
            CPSi_sha1_calc(hash, packet + 3, len + 2);
            CPSi_sha1_result(hash, digest);
            CPSi_sha1_init((unsigned int *)hash);
            CPSi_sha1_calc(hash, *(u8 **)(ctx + 0x1d4), 0x14);
            MI_CpuFill8(pad, 0x5c, 0x28);
            CPSi_sha1_calc(hash, pad, 0x28);
            CPSi_sha1_calc(hash, digest, 0x14);
            CPSi_sha1_result(hash, digest);
            size = 0x14;
            break;
        }
    }
    if (memcmp(packet + 5 + len, digest, size) != 0) {
        ctx[0x455] = 9;
    }
    add1_be8((u8 *)ctx + 0x2ec);
    return len + 5;
}
