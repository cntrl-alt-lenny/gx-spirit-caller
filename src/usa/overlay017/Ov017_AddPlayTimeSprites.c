#include "../game/ov017_core.h"

#define FRAMES_PER_HOUR 216000
#define FRAMES_PER_MINUTE 3600

/* Adds the play time, hours and minutes, and a clock in front of it. x is the right edge. */
void Ov017_AddPlayTimeSprites(ClosetMenu *menu, int x, int y) {
    Sprite sprite;
    int hours = data_02104e6c.playTime / FRAMES_PER_HOUR;
    int minutes = data_02104e6c.playTime / FRAMES_PER_MINUTE % 60;
    int colonX;

    if (hours > 9999) {
        hours = 9999;
        minutes = 59;
    }
    Ov017_AddNumberSprites(menu, minutes, x, y, 2);
    colonX = x - 24;
    sprite.attr01 = ATTR01_X(colonX) | (ATTR01_Y(y) | ATTR01_16X16);
    sprite.attr2 = TIME_COLON_TILE | ATTR2_PRIORITY(1) | ATTR2_PALETTE(1);
    MIi_CpuCopy16(&sprite, func_02005d90(ENGINE_SUB, 0), SPRITE_SIZE);
    x = Ov017_AddNumberSprites(menu, hours, x - 24, y, 0);
    sprite.attr01 = ATTR01_Y(y + 1) | ATTR01_16X16 | ATTR01_X(x - 16);
    sprite.attr2 = TIME_ICON_TILE | ATTR2_PRIORITY(1) | ATTR2_PALETTE(6);
    MIi_CpuCopy16(&sprite, func_02005d90(ENGINE_SUB, 0), SPRITE_SIZE);
}
