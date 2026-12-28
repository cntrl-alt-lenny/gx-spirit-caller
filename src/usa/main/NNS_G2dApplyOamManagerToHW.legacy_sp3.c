#include "../game/copy_sprites.h"

#include <nitro/os_cache.h>

typedef unsigned short u16;
typedef unsigned int u32;
typedef struct {
    int engine;
    u16 firstSprite, lastSprite, nextSprite, firstMatrix;
    u16 lastMatrix;
    u16 nextMatrix;
    u16 managerId;
    u16 pad12;
    int copyWholeRange;
} OamManager;

typedef unsigned char Bank[0x540];
extern Bank gNNS_G2dOamManagerBuffers[];
extern void GX_LoadOAM(const void *src, unsigned int offset, unsigned int size);
extern void GXS_LoadOAM(const void *src, unsigned int offset, u32 size);

static inline int valid_range(OamManager *manager) {
    int valid = 0;

    if (manager->nextMatrix <= manager->lastMatrix + 1) {
        if (manager->firstMatrix <= (u32)manager->lastMatrix) {
            valid = 1;
        }
    }
    return valid;
}

/* Each group of four OAM entries stores one matrix coefficient per entry after six sprite bytes. */
void NNS_G2dApplyOamManagerToHW(OamManager *manager) {
    if (manager->copyWholeRange) {
        int engine = manager->engine;
        unsigned char *ptr = gNNS_G2dOamManagerBuffers[engine] + 0x100 + manager->firstSprite * 8;
        u16 size = (manager->lastSprite - manager->firstSprite + 1) * 8;
        u16 offset = manager->firstSprite << 3;

        DC_FlushRange(ptr, size);
        switch (engine) {
        case 0:
            GX_LoadOAM(ptr, offset, size);
            break;
        case 1:
            GXS_LoadOAM(ptr, offset, size);
            break;
        }
    } else {
        unsigned char *base = gNNS_G2dOamManagerBuffers[manager->engine] + 0x100;
        unsigned char *ptr = (unsigned char *)(base + manager->firstSprite * 8);
        u16 count = manager->lastSprite - manager->firstSprite + 1;
        u16 offset = manager->firstSprite << 3;
        u16 i;

        CopySprites *copy = gNNS_G2dCopySpriteFuncs[manager->engine];
        for (i = 0; i < count; i++) {
            copy(ptr, offset, 6);
            offset += 8;
            ptr += 8;
        }
        if (valid_range(manager)) {
            u32 base = manager->engine;

            base *= sizeof(Bank);
            base += (u32)gNNS_G2dOamManagerBuffers;
            base += 0x100;
            unsigned char *ptr = (unsigned char *)(base + manager->firstMatrix * 32);
            u16 count = ((OamManager *)manager)->lastMatrix - manager->firstMatrix + 1;
            u16 offset = manager->firstMatrix << 5;
            u16 i;

            CopySprites *copy = gNNS_G2dCopySpriteFuncs[manager->engine];
            for (i = 0; i < count; i++) {
                copy(ptr + 6, offset + 6, 2);
                copy(ptr + 14, offset + 14, 2);
                copy(ptr + 22, offset + 22, 2);
                copy(ptr + 30, offset + 30, 2);
                offset += 32;
                ptr += 32;
            }
        }
    }
}
