#include "game/ov009_core.h"

/* The frames of /Common/dialog_unite01, 64 by 32 pixels each. */
enum { FRAME_OTHER = 0x2c, FRAME_CHOSEN = 0x34, FRAME_TOUCHED = 0x3c };
#define FRAME_PALETTE 2

/* Draws a frame around each button of the dialog. */
int Ov009_DrawDialogCursor(Dialog *dialog) {
    int x, y;
    Sprite sprite;
    int offset = (192 - dialog->height) / 2 - 8;
    int frameY = dialog->buttonY + offset;

    if (dialog->phase == DIALOG_WAITS) {
        switch (dialog->type) {
        case DIALOG_OK: {
            int top = frameY + 5;
            int touched = 0;
            int frame;

            Touch_GetPoint(&x, &y);
            if (IS_ON_DIALOG_BUTTON(x, y, OK_X, top)) {
                touched = 1;
            }
            frame = FRAME_CHOSEN;
            if (Touch_IsHeldRaw() != 0 && touched != 0) {
                frame = FRAME_TOUCHED;
            }
            sprite.attr01 = ATTR01_Y(frameY - 2) | (ATTR01_64X32 | ATTR01_X(0x61));
            sprite.attr2 = frame | (ATTR2_PALETTE(FRAME_PALETTE) | ATTR2_PRIORITY(1));
            MIi_CpuCopy16(&sprite, SpriteList_Add(ENGINE_SUB, 0), SPRITE_SIZE);
            break;
        }
        case DIALOG_YES_NO: {
            int i;
            int side = dialog->choice;
            int tiles;
            int touched;
            int top = frameY + 5;

            /* First the button that is chosen, then the other. */
            Touch_GetPoint(&x, &y);
            for (i = 0, tiles = 0; i < 2; i++) {
                int frame;
                int left;

                touched = 0;
                if (side != CHOICE_YES) {
                    if (IS_ON_DIALOG_BUTTON(x, y, NO_X, top)) {
                        touched = 1;
                    }
                    frame = FRAME_CHOSEN - tiles;
                    if (Touch_IsHeldRaw() != 0 && touched != 0) {
                        frame = FRAME_TOUCHED;
                    }
                    left = NO_X - 4;
                } else {
                    if (IS_ON_DIALOG_BUTTON(x, y, YES_X, top)) {
                        touched = 1;
                    }
                    frame = FRAME_CHOSEN - tiles;
                    if (Touch_IsHeldRaw() != 0 && touched != 0) {
                        frame = FRAME_TOUCHED;
                    }
                    left = YES_X - 4;
                }
                sprite.attr01 = ATTR01_Y(frameY - 2) | ATTR01_64X32
                    | ATTR01_X(left - 4);
                sprite.attr2 = frame | (ATTR2_PALETTE(FRAME_PALETTE) | ATTR2_PRIORITY(1));
                MIi_CpuCopy16(&sprite, SpriteList_Add(ENGINE_SUB, 0), SPRITE_SIZE);
                side = 1 - side;
                tiles += FRAME_CHOSEN - FRAME_OTHER;
            }
            break;
        }
        }
    }
    return 1;
}
