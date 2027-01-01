#include "game/ov022_core.h"
#include "game/ov022_message_table.h"

/* Third step: from black to the pictures. Then measures the message, a space being 8 pixels. */
int Ov022_FadeInGameOver(void) {
    GameOver *game = &gOv022_GameOver;
    int brightness;

    REG_DISPCNT = (REG_DISPCNT & ~PLANES_MASK) | PLANES(PLANE_BG0);
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~PLANES_MASK) | PLANES(PLANE_BG0);
    REG_BG0CNT = (REG_BG0CNT & ~BGCNT_PRIORITY) | 3;
    REG_BG1CNT = REG_BG1CNT & ~BGCNT_PRIORITY;
    REG_BG2CNT = (REG_BG2CNT & ~BGCNT_PRIORITY) | 1;
    REG_BG3CNT = (REG_BG3CNT & ~BGCNT_PRIORITY) | 2;
    REG_DB_BG0CNT = REG_DB_BG0CNT & ~BGCNT_PRIORITY;
    REG_DB_BG1CNT = (REG_DB_BG1CNT & ~BGCNT_PRIORITY) | 1;
    REG_DB_BG2CNT = (REG_DB_BG2CNT & ~BGCNT_PRIORITY) | 2;
    REG_DB_BG3CNT = (REG_DB_BG3CNT & ~BGCNT_PRIORITY) | 3;
    GX_DispOn();
    REG_DB_DISPCNT |= DISPLAY_ON;

    gOv022_Allocator.gameOver.timer -= ONE_FRAME;
    if (gOv022_Allocator.gameOver.timer < 0) {
        game->timer = 0;
    }
    brightness = -(game->timer << 4) / game->fadeLength;
    GXx_SetMasterBrightness_((u16 *)&REG_MASTER_BRIGHT, brightness);
    GXx_SetMasterBrightness_((u16 *)&REG_DB_MASTER_BRIGHT, brightness);
    if (game->timer == 0) {
        int i;
        int letter;
        int length;

        GXx_SetMasterBrightness_((u16 *)&REG_MASTER_BRIGHT, 0);
        GXx_SetMasterBrightness_((u16 *)&REG_DB_MASTER_BRIGHT, 0);
        gOv022_Allocator.gameOver.fadeLength = 0;
        gOv022_Allocator.gameOver.timer = 0;
        REG_DISPCNT = (REG_DISPCNT & ~PLANES_MASK) | PLANES(PLANE_BG0 | PLANE_OBJ);
        length = MESSAGE_LENGTH_AT(gSave.language);
        game->messageWidth = 0;
        for (i = 0; i < length; i++) {
            letter = MESSAGE_LETTERS_AT(gSave.language)[i];
            if (letter == SPACE) {
                game->messageWidth += 8;
            } else {
                game->messageWidth += gOv022_LetterWidths[letter];
            }
        }
        return 1;
    }
    return 0;
}
