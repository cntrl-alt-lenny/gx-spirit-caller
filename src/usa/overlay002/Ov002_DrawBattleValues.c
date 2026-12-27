#include "game/ov002_status.h"
#include <nnsys/g2d.h>

extern struct { int player, other, direct; } gOv002_Battle;
extern int data_ov002_022cd65c[];
typedef struct { int value; int rest[13]; } PlayerField;
extern PlayerField data_ov002_022cd348[];
extern PlayerField data_ov002_022cd354[], data_ov002_022cd358[];
extern PlayerField data_ov002_022cd35c[], data_ov002_022cd360[];
extern unsigned char data_ov002_022d0e9c[];

void Ov002_DrawBattleValues(Ov002StatusPanel *status, int side) {
    Ov002StatusSprite sprite;
    int defendingOrTile, playerOrDigits, x, i, value, baseValue;

    if (status->showBattleValues == 0) {
        return;
    }
    if (gOv002_Battle.direct != 0 && side != gOv002_Battle.player) {
        return;
    }
    sprite.attr = 0x2000;
    sprite.tile = 0;
    x = side == data_ov002_022cd65c[1] ? 0x20 : 0x98;
    playerOrDigits = side == gOv002_Battle.player ? gOv002_Battle.player : 1 -
            gOv002_Battle.player;
    defendingOrTile = 0;
    if (side != gOv002_Battle.player) {
        if (data_ov002_022cd348[playerOrDigits].value != 0) {
            defendingOrTile = 1;
        }
    }
    i = 0;
    do {
        sprite.attr = ((x & 0x1ff) << 16) | ((sprite.attr & 0xfe00ff00) | 0xb0);
        sprite.tile = (sprite.tile & ~0x3ff) | ((0x3480 + ((defendingOrTile * 3 + 10 + i) << 6)) /
                32);
        NNS_G2dEntryOamManagerOam(data_ov002_022d0e9c, &sprite, 1);
        x += 8;
        i++;
    } while (i < 3);
    x += 0x28;
    if (defendingOrTile != 0) {
        value = data_ov002_022cd360[playerOrDigits].value;
        baseValue = data_ov002_022cd358[playerOrDigits].value;
    } else {
        value = data_ov002_022cd35c[playerOrDigits].value;
        baseValue = data_ov002_022cd354[playerOrDigits].value;
    }
    playerOrDigits = value;
    if (playerOrDigits > baseValue) {
        defendingOrTile = 0x3880;
    } else if (playerOrDigits < baseValue) {
        defendingOrTile = 0x3b00;
    } else {
        defendingOrTile = 0x3480;
    }
    do {
        sprite.attr = ((x & 0x1ff) << 16) | ((sprite.attr & 0xfe00ff00) | 0xb0);
        sprite.tile = (sprite.tile & ~0x3ff) | ((defendingOrTile + ((playerOrDigits % 10) << 6)) /
                32);
        NNS_G2dEntryOamManagerOam(data_ov002_022d0e9c, &sprite, 1);
        playerOrDigits /= 10;
        x -= 8;
    } while (playerOrDigits != 0);
}
