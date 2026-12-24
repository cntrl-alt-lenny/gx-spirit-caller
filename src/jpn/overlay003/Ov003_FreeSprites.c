#include "../game/ov003_core.h"

#define FREE_SPRITES(set) \
    if ((set).files[0]) { \
        SpriteSet_Free((set).animationBank, (set).sprites, (set).files); \
        (set).files[1] = 0; \
        (set).files[0] = 0; \
    }

int Ov003_FreeSprites(Janken *janken) {
    int side, part;

    for (side = 0; side < SIDES; side++) {
        FREE_SPRITES(janken->coins[side].shine)
        FREE_SPRITES(janken->coins[side].cursor)
        FREE_SPRITES(janken->coins[side].coin)
        FREE_SPRITES(janken->orders[side].bar)
        FREE_SPRITES(janken->orders[side].cursor)
        for (part = 0; part < PARTS; part++) {
            if (janken->figures[side].files[part][0]) {
                SpriteSet_Free(janken->figures[side].animationBanks[part],
                    janken->figures[side].sprites[part], janken->figures[side].files[part]);
                janken->figures[side].files[part][1] = 0;
                janken->figures[side].files[part][0] = 0;
            }
        }
    }
    FREE_SPRITES(janken->clock)
    return 1;
}
