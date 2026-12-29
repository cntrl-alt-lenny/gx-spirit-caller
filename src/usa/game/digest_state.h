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

extern unsigned int gMd5SineTable[64];

#endif
