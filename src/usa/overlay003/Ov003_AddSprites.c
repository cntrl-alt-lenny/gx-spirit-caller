#include "../game/ov003_core.h"

#define SIGNAL_X 240
#define SIGNAL_Y 0
#define ATTR01_256_COLOURS 0x2000

int Ov003_AddSprites(Janken *janken) {
    int level;
    Sprite sprite;

    if (Link_GetKind() != LINK_NONE) {
        level = Link_GetSignalStrength();
        sprite.attr01 = ATTR01_16X16 | ATTR01_X(SIGNAL_X) | ATTR01_Y(SIGNAL_Y) | ATTR01_256_COLOURS;
        sprite.attr2 = (level << 1) | ATTR2_PRIORITY(2);
        MIi_CpuCopy16(&sprite, SpriteList_Add(ENGINE_MAIN, 0), SPRITE_SIZE);
    }
    Ov003_AddFigure(janken, SIDE_PLAYER);
    Ov003_AddFigure(janken, SIDE_OPPONENT);
    Ov003_AddCoins(janken);
    Ov003_AddOrderBars(janken);
    if (Link_GetKind() == LINK_WIFI) {
        Ov003_AddClock(janken);
    }
    return 1;
}
