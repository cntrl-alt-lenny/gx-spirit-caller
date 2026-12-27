#include <nitro/cps_hash.h>

typedef struct {
    unsigned char pad[0x14];
    unsigned int count_hi, count_lo;
    unsigned char buf[64];
} ShaCtx;

typedef struct {
    unsigned char pad[0x10];
    unsigned int count_lo, count_hi;
    unsigned char buf[64];
} MdCtx;

extern void CPSi_rc4_init(void *ctx, unsigned char *key, int length);

void create_key_block(unsigned char *self) {
    int a, b, c;
    int total;
    int i, j, offset;
    unsigned char buf[21];
    unsigned char *ctx;

    switch (*(unsigned short *)(self + 0x32)) {
    case 4:
        a = 16;
        b = 16;
        c = 0;
        break;
    case 5:
        a = 20;
        b = 16;
        c = 0;
        break;
    }
    total = (a + b + c) * 2;
    for (i = 0; i * 16 < total; i++) {
        ctx = self + 0x348;
        CPSi_sha1_init((unsigned int *)ctx);
        buf[0] = i + 0x41;
        for (j = 0; j < i + 1; j++) {
            CPSi_sha1_calc((ShaCtx *)ctx, buf, 1);
        }
        CPSi_sha1_calc((ShaCtx *)ctx, self, 0x30);
        CPSi_sha1_calc((ShaCtx *)ctx, self + 0x54, 0x20);
        CPSi_sha1_calc((ShaCtx *)ctx, self + 0x34, 0x20);
        CPSi_sha1_result(ctx, buf + 1);
        ctx = self + 0x3fc;
        CPSi_md5_init((unsigned int *)ctx);
        CPSi_md5_calc((MdCtx *)ctx, self, 0x30);
        CPSi_md5_calc((MdCtx *)ctx, buf + 1, 0x14);
        CPSi_md5_result((char *)ctx, (char *)(self + 0x74 + i * 16));
    }
    if (self[0x454]) {
        *(unsigned char **)(self + 0x1d4) = self + 0x74;
        *(unsigned char **)(self + 0x1d8) = *(unsigned char **)(self + 0x1d4) + a * 2;
        *(unsigned char **)(self + 0xbc) = self + 0x74 + a;
        *(unsigned char **)(self + 0xc0) = *(unsigned char **)(self + 0xbc) + a + b;
    } else {
        *(unsigned char **)(self + 0xbc) = self + 0x74;
        *(unsigned char **)(self + 0xc0) = *(unsigned char **)(self + 0xbc) + a * 2;
        *(unsigned char **)(self + 0x1d4) = self + 0x74 + a;
        *(unsigned char **)(self + 0x1d8) = *(unsigned char **)(self + 0x1d4) + a + b;
    }
    CPSi_rc4_init(self + 0x1e0, *(unsigned char **)(self + 0x1d8), 16);
    CPSi_rc4_init(self + 0xc8, *(unsigned char **)(self + 0xc0), 16);
}
