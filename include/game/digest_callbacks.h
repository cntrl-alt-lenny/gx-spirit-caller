#ifndef GAME_DIGEST_CALLBACKS_H
#define GAME_DIGEST_CALLBACKS_H

#include "digest_state.h"

typedef struct {
    int digestSize;
    int blockSize;
    Sha1Ctx *ctx;
    unsigned char *digest;
    void (*init)(Sha1Ctx *);
    void (*update)(Sha1Ctx *, const unsigned char *, unsigned int);
} DigestTemplate;

typedef struct DigestCallbacks {
    DigestTemplate prefix;
    void (*final)(Sha1Ctx *, unsigned char *);
} DigestCallbacks;

#endif
