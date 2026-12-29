#include "../game/ov002_duel_info.h"
#include "../game/ov002_oam.h"
#include "../game/ov002_status.h"
#include <nnsys/g2d.h>
#include "../game/ov002_battle.h"
#include "../game/ov002_request.h"

extern int gSharedState[];

void Ov002_DrawPhaseAndMatchStatus(Ov002StatusPanel *status) {
    Ov002StatusSprite sprite;
    int spread, kind, y, x;

    if (status->turnPlayer < 0) {
        return;
    }
    y = 10;
    if (status->phaseScale > 128) {
        spread = (256 - status->phaseScale) * 50 / 128;
        kind = status->previousPhase;
    } else {
        spread = status->phaseScale * 50 / 128;
        kind = status->phase;
    }
    if (status->slide < 4) {
        y -= (4 - status->slide) * 8;
    }
    sprite.attr = 0x40002000;
    sprite.tile = 0;
    if (kind != 7) {
        for (int i = 0; i < 2; i++) {
            x = spread * (1 - i * 2) + (70 + i * 100);
            sprite.attr = (sprite.attr & 0xfe00ff00) | (y & 255) | ((x & 511) << 16);
            sprite.tile = (sprite.tile & ~1023) | ((0x2e80 + ((status->tick / 16) & 3) * 256) / 32);
            NNS_G2dEntryOamManagerOam(&gOv002_DuelSpriteOamManager, &sprite, 1);
        }
        for (int i = 0; i < 5; i++) {
            x = 88 + i * 16;
            if (70 + spread < x && x < 170 - spread) {
                sprite.attr = (sprite.attr & 0xfe00ff00) | (y & 255) | ((x & 511) << 16);
                sprite.tile = (sprite.tile & ~1023) | ((0x2980 + i * 256) / 32);
                NNS_G2dEntryOamManagerOam(&gOv002_DuelSpriteOamManager, &sprite, 1);
            }
        }
    }
    y = 10 - (4 - status->slide) * 8;
    for (int i = 0; i < 2; i++) {
        x = i == (gOv002_DuelInfo.localPlayer ^ 1) ? 189 : 52;
        sprite.attr = (sprite.attr & 0xfe00ff00) | (y & 255) | ((x & 511) << 16);
        x = (Ov002_IsWaitingForPlayer(i) == 0) * 256;
        unsigned short old = sprite.tile;
        x = (0x3d80 + x) / 32;
        sprite.tile = (old & ~1023) | x;
        NNS_G2dEntryOamManagerOam(&gOv002_DuelSpriteOamManager, &sprite, 1);
    }
    kind = 1;
    if (gSharedState[0xb88 / 4] != 1 && gSharedState[0xb88 / 4] != 2) {
        kind = 0;
    }
    if (kind) {
        sprite.attr &= 0x3fff3fff;
        y += 16;
        for (int i = 0; i < 2; i++) {
            x = i == (gOv002_DuelInfo.localPlayer ^ 1) ? 189 : 52;
            int j = gSharedState[0xb94 / 4 + i];
            sprite.attr = (sprite.attr & 0xfe00ff00) | (y & 255) | ((x & 511) << 16);
            sprite.tile = (sprite.tile & ~1023) | ((0x3280 + (i * 2 + (j > i)) * 64) / 32);
            NNS_G2dEntryOamManagerOam(&gOv002_DuelSpriteOamManager, &sprite, 1);
            sprite.attr = (sprite.attr & 0xfe00ff00) | (y & 255) | (((x + 8) & 511) << 16);
            sprite.tile = (sprite.tile & ~1023) | ((0x3280 + (i * 2 + (j > (i == 0))) * 64) / 32);
            NNS_G2dEntryOamManagerOam(&gOv002_DuelSpriteOamManager, &sprite, 1);
        }
    }
    if (status->promptHidden == 0 && gOv002_PlayerTypes[gOv002_DuelInfo.localPlayer] == 0 &&
            Ov002_IsWaitingForPlayer(gOv002_DuelInfo.localPlayer) != 0) {
        x = (status->tick / 8 & 3) + 157;
        sprite.attr = (sprite.attr & 0x3fff3fff) | 0x80000000;
        sprite.tile = (sprite.tile & ~1023) | 508;
        sprite.attr = ((sprite.attr & 0xfe00ff00) | (unsigned char)x) | 0x700000;
        NNS_G2dEntryOamManagerOam(&gOv002_DuelSpriteOamManager, &sprite, 1);
        sprite.attr = (sprite.attr & 0xfe00ff00) | (unsigned char)x | 0xd40000;
        NNS_G2dEntryOamManagerOam(&gOv002_DuelSpriteOamManager, &sprite, 1);
        sprite.attr = (sprite.attr & 0xfe00ff00) | (unsigned char)x | 0xc0000;
        NNS_G2dEntryOamManagerOam(&gOv002_DuelSpriteOamManager, &sprite, 1);
    }
    if (status->playerScale != 0) {
        return;
    }
}
