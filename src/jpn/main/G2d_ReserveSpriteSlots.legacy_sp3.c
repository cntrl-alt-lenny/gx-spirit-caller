#include "../game/scene2d.h"

#define SLOT_FREE 0xffff

/* For each screen: who holds each sprite and each affine matrix, and the sprites themselves. */
typedef struct {
    u16 spriteOwner[0x80];
    u16 oam[0x200];
    u16 affineOwner[0x20];
} OamBuffers;

extern OamBuffers gNNS_G2dOamManagerBuffers[];
extern u16 gOamManagerNextId;

static inline int IsRangeFree(u16 *owners, u16 first, u16 last) {
    u16 *p = (u16 *)((char *)owners + first * sizeof(*owners));
    u16 *end = (u16 *)((char *)owners + last * sizeof(*owners));

    while (p <= end) {
        if (*p != SLOT_FREE) {
            return 0;
        }
        p++;
    }
    return 1;
}

/* The check includes last, but this fill leaves it free for both sprites and matrices. */
static inline void ClaimRange(u16 *owners, u16 first, u16 last, u16 id) {
    MIi_CpuClear16(id, (void *)((int)owners + first * sizeof(*owners)),
        (last - first) * sizeof(*owners));
}

static inline u16 *GetAffineOwners(int screen) {
    OamBuffers *buffers = &gNNS_G2dOamManagerBuffers[screen];

    return buffers->affineOwner;
}

static inline u16 TakeNextId(void) {
    return gOamManagerNextId++;
}

/* Sets up a manager with `count` sprites from `first` on and a quarter as many affine matrices.
 * Returns 0 when some of them are taken. */
int G2d_ReserveSpriteSlots(SpriteManager *manager, u16 first, u16 count, int screen) {
    OamBuffers *buffers = &gNNS_G2dOamManagerBuffers[screen];
    {
        u16 last = first + (count - 1);
        u16 *owners = buffers->spriteOwner;

        if (IsRangeFree(owners, first, last)) {
            manager->oam.id = TakeNextId();
            manager->oam.sprites.from = first;
            manager->oam.sprites.to = last;
            manager->oam.sprites.current = first;
            ClaimRange(owners, first, last, manager->oam.id);
        } else {
            return 0;
        }
    }
    {
        u16 firstAffine = first >> 2;
        u16 affineCount = count >> 2;
        u16 lastAffine = firstAffine + (affineCount - 1);
        u16 *owners = GetAffineOwners(screen);

        if (IsRangeFree(owners, firstAffine, lastAffine)) {
            manager->oam.matrices.from = firstAffine;
            manager->oam.matrices.to = lastAffine;
            manager->oam.matrices.current = firstAffine;
            ClaimRange(owners, firstAffine, lastAffine, manager->oam.id);
        } else {
            return 0;
        }
    }
    manager->oam.copyWholeRange = 1;
    manager->oam.index = screen;
    return 1;
}
