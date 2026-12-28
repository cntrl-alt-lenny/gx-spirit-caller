#include "../game/ov002_status.h"
#include <nnsys/g2d.h>

extern struct { int player, other, direct; } gOv002_Battle;
extern int gOv002_DuelInfo[];
typedef struct { int value; int rest[13]; } PlayerField;
extern PlayerField gOv002_BattleSides_Defending[];
extern PlayerField gOv002_BattleSides_BaseAttack[], gOv002_BattleStats_BaseDefense[];
extern PlayerField gOv002_BattleStats_Attack[], gOv002_BattleStats_Defense[];
extern unsigned char gOv002_DuelSpriteOamManager[];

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
    x = side == gOv002_DuelInfo[1] ? 0x20 : 0x98;
    playerOrDigits = side == gOv002_Battle.player ? gOv002_Battle.player : 1 -
            gOv002_Battle.player;
    defendingOrTile = 0;
    if (side != gOv002_Battle.player) {
        if (gOv002_BattleSides_Defending[playerOrDigits].value != 0) {
            defendingOrTile = 1;
        }
    }
    i = 0;
    do {
        sprite.attr = ((x & 0x1ff) << 16) | ((sprite.attr & 0xfe00ff00) | 0xb0);
        sprite.tile = (sprite.tile & ~0x3ff) | ((0x3480 + ((defendingOrTile * 3 + 10 + i) << 6)) /
                32);
        NNS_G2dEntryOamManagerOam(gOv002_DuelSpriteOamManager, &sprite, 1);
        x += 8;
        i++;
    } while (i < 3);
    x += 0x28;
    if (defendingOrTile != 0) {
        value = gOv002_BattleStats_Defense[playerOrDigits].value;
        baseValue = gOv002_BattleStats_BaseDefense[playerOrDigits].value;
    } else {
        value = gOv002_BattleStats_Attack[playerOrDigits].value;
        baseValue = gOv002_BattleSides_BaseAttack[playerOrDigits].value;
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
        NNS_G2dEntryOamManagerOam(gOv002_DuelSpriteOamManager, &sprite, 1);
        playerOrDigits /= 10;
        x -= 8;
    } while (playerOrDigits != 0);
}
