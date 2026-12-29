#ifndef GAME_DIGEST_STATE_H_
#define GAME_DIGEST_STATE_H_

typedef struct Md5Context {
    unsigned int state[4];
    unsigned long long count;
    unsigned char buf[64];
} Md5Context;

typedef struct Sha1Ctx {
    unsigned int h[5];
    unsigned int count_lo;
    unsigned int count_hi;
    int used;
    unsigned char buf[64];
} Sha1Ctx;

typedef void (*Hash2BlockFunction)(Sha1Ctx *, const unsigned char *, unsigned int);
extern Hash2BlockFunction gDgtHash2BlockFunc;
extern unsigned int gMd5SineTable[64];

extern void DGT_Hash1GetDigest_R(unsigned char *out, Md5Context *ctx);
extern void DGT_Hash1Reset(Md5Context *ctx);
extern void DGT_Hash1SetSource(Md5Context *ctx, const unsigned char *data, unsigned int len);
extern void DGT_Hash2CalcHmac(unsigned char *output, const unsigned char *data, int size,
    const unsigned char *key, int keySize);
extern void DGT_Hash2GetDigest(Sha1Ctx *ctx, unsigned char *out);
extern void DGT_Hash2Reset(Sha1Ctx *ctx);
extern void DGT_Hash2SetSource(Sha1Ctx *ctx, const unsigned char *data, unsigned int len);
extern void ProcessBlock(Md5Context *ctx);

#endif
