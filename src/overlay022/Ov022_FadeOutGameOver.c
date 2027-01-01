#include "game/ov022_core.h"

/* Fifth step: to black, then the layers go off. */
int Ov022_FadeOutGameOver(void) {
    GameOver *game = &gOv022_GameOver;
    int brightness;

    gOv022_Allocator.gameOver.timer -= ONE_FRAME;
    if (gOv022_Allocator.gameOver.timer < 0) {
        game->timer = 0;
    }
    brightness = -16 - -(game->timer << 4) / game->fadeLength;
    GXx_SetMasterBrightness_((u16 *)&REG_MASTER_BRIGHT, brightness);
    GXx_SetMasterBrightness_((u16 *)&REG_DB_MASTER_BRIGHT, brightness);
    if (game->timer != 0) {
        return 0;
    }

    game->timer = 0;
    game->fadeLength = 0;
    GXx_SetMasterBrightness_((u16 *)&REG_MASTER_BRIGHT, -16);
    GXx_SetMasterBrightness_((u16 *)&REG_DB_MASTER_BRIGHT, -16);
    REG_DISPCNT &= ~PLANES_MASK;
    REG_DB_DISPCNT &= ~PLANES_MASK;
    return 1;
}
