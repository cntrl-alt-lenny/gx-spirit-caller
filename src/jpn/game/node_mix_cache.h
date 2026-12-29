#ifndef GAME_NODE_MIX_CACHE_H_
#define GAME_NODE_MIX_CACHE_H_

typedef struct {
    int m[4][4];
} Mtx44;

typedef struct {
    int m[3][3];
} Mtx33;

typedef struct {
    Mtx44 pos;
    Mtx33 nrm;
} CachedMtx;

extern CachedMtx gG3dNodeMixMtxCache[64];

#endif
