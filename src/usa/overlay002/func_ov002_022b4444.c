/* Draws the same as the European version. Here the tile is also set for the turn plate, where it is
 * replaced before use. */
#include "../game/ov002_oam.h"
#include "../game/scene2d.h"
#include "../game/ov002_status.h"
#include "../game/ov002_turn.h"

#define SHAPE_MASK 0xfe00ff00               /* everything but the position */
#define TILE_MASK 0x3ff
#define SIZE_MASK 0xc000c000

extern int rand(void);

/* Draw both portraits, which shake at the start of some changes of the life points, then the turn
 * number on its plate, at the side of the player whose turn it is. */
void Ov002_DrawPortraitsAndTurn(Ov002StatusPanel *status) {
    Ov002StatusSprite sprite, extra;
    int i, x, plateX, digitX, turn;
    void *manager;

    sprite.attr = ATTR01_64X64 | ATTR01_256_COLOURS;
    sprite.tile = ATTR2_PRIORITY(1);
    for (i = 0; i < 2; i++) {
        if (i == (DUEL_INFO.localPlayer ^ 1)) {
            x = (STATUS_SLIDE_END - status->slide) * 16 + 207;
            sprite.tile = (sprite.tile & ~TILE_MASK) | 0xa0;
        } else {
            int hasMark;

            x = 1 - ((STATUS_SLIDE_END - status->slide) << 4);
            sprite.tile = (sprite.tile & ~TILE_MASK) | 0x20;
            hasMark = 1;
            if (gSharedState.duelType != 1 && gSharedState.duelType != 2) {
                hasMark = 0;
            }
            if (hasMark) {
                extra.attr = ATTR01_16X16 | ATTR01_256_COLOURS | ATTR01_Y(1) | ATTR01_X(x);
                extra.tile = 0x19c;
                NNS_G2dEntryOamManagerOam(&gOv002_DuelSpriteOamManager, &extra, 1);
            }
        }
        if (status->changeTimer > LIFE_COUNT_START && status->change[i] != 0 &&
                (status->changeMode == 1 || (u32)status->changeMode == 2)) {
            x += rand() % 5 - 2;
        }
        sprite.attr = ATTR01_X(x) | ((sprite.attr & SHAPE_MASK) | ATTR01_Y(1));
        NNS_G2dEntryOamManagerOam(&gOv002_DuelSpriteOamManager, &sprite, 1);
    }
    if (status->turnPlayer < 0) {
        return;
    }

    /* While playerScale is above 128 the plate is on the other side. Near 128 it is moved out. */
    if ((status->playerScale > 128) ^ (status->turnPlayer == (DUEL_INFO.localPlayer ^ 1))) {
        int distance = status->playerScale - 128;

        if (distance < 0) {
            distance = -distance;
        }
        {
            int edge = (STATUS_SLIDE_END - status->slide) * 16 + 206;

            plateX = edge + (64 - distance / 2);
        }
        sprite.tile = (sprite.tile & ~TILE_MASK) | 0xa0;
    } else {
        int distance = status->playerScale - 128;

        if (distance < 0) {
            distance = -distance;
        }
        plateX = -(((STATUS_SLIDE_END - status->slide) << 4) + (64 - distance / 2));
        sprite.tile = (sprite.tile & ~TILE_MASK) | 0x20;
    }

    digitX = plateX;
    turn = TURN.turnCount + 1;
    if ((u32)turn >= 99) {
        turn = 99;
    }
    sprite.attr = ATTR01_256_COLOURS;
    sprite.tile = ATTR2_PRIORITY(1);
    digitX -= 15;
    if (turn != 0) {
        manager = &gOv002_DuelSpriteOamManager;
        do {
            int offset = 0x2400 + (turn % 10) * 64;

            sprite.attr = ATTR01_X(digitX + 40) | ((sprite.attr & SHAPE_MASK) | ATTR01_Y(42));
            sprite.tile = (sprite.tile & ~TILE_MASK) | (offset / TILE_SIZE);
            NNS_G2dEntryOamManagerOam(manager, &sprite, 1);
            digitX -= 7;
            turn /= 10;
        } while (turn != 0);
    }

    sprite.attr = (sprite.attr & ~SIZE_MASK) | ATTR01_64X32;
    sprite.tile = (sprite.tile & ~ATTR2_PALETTE_MASK) | ATTR2_PALETTE(15);
    sprite.attr &= ~ATTR01_MODE_MASK;
    sprite.attr &= ~ATTR01_256_COLOURS;
    sprite.tile &= ~TILE_MASK;
    sprite.attr = (sprite.attr & SHAPE_MASK) | ATTR01_Y(18) | ATTR01_X(plateX);
    NNS_G2dEntryOamManagerOam(&gOv002_DuelSpriteOamManager, &sprite, 1);
    sprite.attr = (sprite.attr & SHAPE_MASK) | ATTR01_X(plateX);
    NNS_G2dEntryOamManagerOam(&gOv002_DuelSpriteOamManager, &sprite, 1);
    if ((status->playerScale > 128) ^ (status->turnPlayer == DUEL_INFO.localPlayer)) {
        OBJ_PALETTE(15)[15] = 0x7a6e;
        OBJ_PALETTE(15)[14] = 0x69c9;
    } else {
        OBJ_PALETTE(15)[15] = 0x459e;
        OBJ_PALETTE(15)[14] = 0x3519;
    }
}
