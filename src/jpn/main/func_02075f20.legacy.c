typedef unsigned char u8;
typedef struct { u8 pad[0x10]; unsigned int lo, hi; u8 buf[64]; } MD5Ctx;
typedef struct { u8 pad[0x14]; unsigned int hi, lo; u8 buf[64]; } SHA1Ctx;
extern int func_0207615c(char *p, int b, int c);
extern void func_02076178(unsigned char *p);
extern void func_02077d70(char *a, char *b);
extern void func_02077de4(MD5Ctx *c, unsigned char *data, unsigned int len);
extern void func_02077ea4(unsigned int *self);
extern void func_020783b0(void *a0, void *a1);
extern void func_02078424(SHA1Ctx *c, unsigned char *data, unsigned int len);
extern void func_020784e4(unsigned int *self);
extern void func_02094500(void *dst, int value, unsigned int size);
extern int func_020a734c(unsigned char *p0, unsigned char *p1, int count);
int func_02075f20(char *ctx, u8 *packet) {
    u8 digest[0x14];
    u8 pad[0x30];
    int len;
    int size;
    len = func_0207615c(ctx, (int)(packet + 5), (packet[3] << 8) + packet[4]);
    switch (*(unsigned short *)(ctx + 0x32)) {
    case 4: {
        MD5Ctx *hash;
        len -= 0x10;
        packet[3] = len >> 8;
        packet[4] = len;
        hash = (MD5Ctx *)(ctx + 0x3fc);
        func_02077ea4((unsigned int *)hash);
        func_02077de4(hash, *(u8 **)(ctx + 0x1d4), 0x10);
        func_02094500(pad, 0x36, 0x30);
        func_02077de4(hash, pad, 0x30);
        func_02077de4(hash, (u8 *)ctx + 0x2e4, 8);
        func_02077de4(hash, packet, 1);
        func_02077de4(hash, packet + 3, len + 2);
        func_02077d70((char *)hash, (char *)digest);
        func_02077ea4((unsigned int *)hash);
        func_02077de4(hash, *(u8 **)(ctx + 0x1d4), 0x10);
        func_02094500(pad, 0x5c, 0x30);
        func_02077de4(hash, pad, 0x30);
        func_02077de4(hash, digest, 0x10);
        func_02077d70((char *)hash, (char *)digest);
        size = 0x10;
        break;
    }
    case 5: {
        SHA1Ctx *hash;
        len -= 0x14;
        packet[3] = len >> 8;
        packet[4] = len;
        hash = (SHA1Ctx *)(ctx + 0x348);
        func_020784e4((unsigned int *)hash);
        func_02078424(hash, *(u8 **)(ctx + 0x1d4), 0x14);
        func_02094500(pad, 0x36, 0x28);
        func_02078424(hash, pad, 0x28);
        func_02078424(hash, (u8 *)ctx + 0x2e4, 8);
        func_02078424(hash, packet, 1);
        func_02078424(hash, packet + 3, len + 2);
        func_020783b0(hash, digest);
        func_020784e4((unsigned int *)hash);
        func_02078424(hash, *(u8 **)(ctx + 0x1d4), 0x14);
        func_02094500(pad, 0x5c, 0x28);
        func_02078424(hash, pad, 0x28);
        func_02078424(hash, digest, 0x14);
        func_020783b0(hash, digest);
        size = 0x14;
        break;
    }
    }
    if (func_020a734c(packet + 5 + len, digest, size) != 0) ctx[0x455] = 9;
    func_02076178((u8 *)ctx + 0x2ec);
    return len + 5;
}

