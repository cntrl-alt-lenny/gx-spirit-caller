#include <nitro/cps_hash.h>
#include <nitro/mi.h>

typedef struct {
    unsigned char pad[0x10];
    unsigned int count_lo, count_hi;
    unsigned char buf[64];
} MD5Ctx;

typedef struct {
    unsigned char pad[0x14];
    unsigned int count_hi, count_lo;
    unsigned char buf[64];
} SHACtx;

extern void add1_be8(unsigned char *p);
extern void CPSi_rc4_crypt(unsigned char *ctx, unsigned char *data, int length);

int make_ciphertext(unsigned char *ctx, unsigned char *packet) {
    int length;
    unsigned char *end;
    unsigned char pad[0x30];

    length = (packet[3] << 8) + packet[4];
    end = packet + 5 + length;
    switch (*(unsigned short *)(ctx + 0x32)) {
        case 4: {
            MD5Ctx *hash = (MD5Ctx *)(ctx + 0x3fc);

            CPSi_md5_init((unsigned int *)hash);
            CPSi_md5_calc(hash, *(unsigned char **)(ctx + 0xbc), 0x10);
            MI_CpuFill8(pad, 0x36, 0x30);
            CPSi_md5_calc(hash, pad, 0x30);
            CPSi_md5_calc(hash, ctx + 0x1cc, 8);
            CPSi_md5_calc(hash, packet, 1);
            CPSi_md5_calc(hash, packet + 3, length + 2);
            CPSi_md5_result((char *)hash, (char *)end);
            CPSi_md5_init((unsigned int *)hash);
            CPSi_md5_calc(hash, *(unsigned char **)(ctx + 0xbc), 0x10);
            MI_CpuFill8(pad, 0x5c, 0x30);
            CPSi_md5_calc(hash, pad, 0x30);
            CPSi_md5_calc(hash, end, 0x10);
            CPSi_md5_result((char *)hash, (char *)end);
            length += 0x10;
            break;
        }
        case 5: {
            SHACtx *hash = (SHACtx *)(ctx + 0x348);

            CPSi_sha1_init((unsigned int *)hash);
            CPSi_sha1_calc(hash, *(unsigned char **)(ctx + 0xbc), 0x14);
            MI_CpuFill8(pad, 0x36, 0x28);
            CPSi_sha1_calc(hash, pad, 0x28);
            CPSi_sha1_calc(hash, ctx + 0x1cc, 8);
            CPSi_sha1_calc(hash, packet, 1);
            CPSi_sha1_calc(hash, packet + 3, length + 2);
            CPSi_sha1_result(hash, end);
            CPSi_sha1_init((unsigned int *)hash);
            CPSi_sha1_calc(hash, *(unsigned char **)(ctx + 0xbc), 0x14);
            MI_CpuFill8(pad, 0x5c, 0x28);
            CPSi_sha1_calc(hash, pad, 0x28);
            CPSi_sha1_calc(hash, end, 0x14);
            CPSi_sha1_result(hash, end);
            length += 0x14;
            break;
        }
    }
    packet[3] = length >> 8;
    packet[4] = length;
    CPSi_rc4_crypt(ctx + 0xc8, packet + 5, length);
    add1_be8(ctx + 0x1d4);
    return length + 5;
}
