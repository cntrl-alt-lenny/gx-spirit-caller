#ifndef GAME_DIGEST_CALLBACKS_H
#define GAME_DIGEST_CALLBACKS_H

#include "game/digest_state.h"

typedef struct DigestCallbacks {
    int f0;
    int f4;
    Sha1Ctx *ctx;
    unsigned char *digest;
    void (*init)(Sha1Ctx *);
    void (*update)(Sha1Ctx *, const unsigned char *, unsigned int);
    void (*final)(Sha1Ctx *, unsigned char *);
} DigestCallbacks;

#endif
