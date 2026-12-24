#include "../game/ov005_local.h"

/* The pictures of a button: chosen, not chosen, touched. */
#define TILE_BUTTON 39
#define TILE_BUTTON_TOUCHED 47
#define BUTTON_ATTR2(tile) ((tile) | (ATTR2_PRIORITY(1) | ATTR2_PALETTE(6)))

/* Adds the pictures of the buttons; the letters are part of BG0. */
int Ov005_AddDialogSprites(Dialog *dialog) {
    int y, isTouched, top;

    top = (SCREEN_HEIGHT - dialog->height) / 2 - 8;
    y = dialog->buttonY + top;
    isTouched = 0;
    int touchX, touchY;
    Sprite sprite;

    if (dialog->state == DIALOG_OPEN) {
        Touch_GetPoint(&touchX, &touchY);
        switch (dialog->flags & DIALOG_BUTTONS) {
        case DIALOG_OK: {
            int buttonY = dialog->buttonY + top + 5;
            int tile;

            /* The original compares x with the top edge too, instead of the left one, 104. */
            if (touchX >= buttonY && touchY >= buttonY && touchX < 152
                && touchY < buttonY + DIALOG_BUTTON_HEIGHT) {
                isTouched = 1;
            }
            tile = TILE_BUTTON;
            if (Touch_IsHeldRaw() && isTouched) {
                tile = TILE_BUTTON_TOUCHED;
            }
            sprite.attr01 = ATTR01_Y(y - 2) | (ATTR01_64X32 | ATTR01_X(97));
            sprite.attr2 = BUTTON_ATTR2(tile);
            MIi_CpuCopy16(&sprite, SpriteList_Add(ENGINE_SUB, 0), SPRITE_SIZE);
            break;
        }
        case DIALOG_YES_NO: {
            int i = isTouched;
            int choice;
            int buttonY = dialog->buttonY + top + 5;
            int offset = i;

            /* The chosen one first. */
            choice = dialog->choice;
            for (; i < 2; i++) {
                int isTouched = 0;
                int tile;
                int x;

                if (choice) {
                    if (IS_ON_NO(touchX, touchY, buttonY)) {
                        isTouched = 1;
                    }
                    tile = TILE_BUTTON - offset;
                    if (Touch_IsHeldRaw() && isTouched) {
                        tile = TILE_BUTTON_TOUCHED;
                    }
                    x = 156;
                } else {
                    if (IS_ON_YES(touchX, touchY, buttonY)) {
                        isTouched = 1;
                    }
                    tile = TILE_BUTTON - offset;
                    if (Touch_IsHeldRaw() && isTouched) {
                        tile = TILE_BUTTON_TOUCHED;
                    }
                    x = 44;
                }
                sprite.attr01 = ATTR01_Y(y - 2) | ATTR01_64X32 | ATTR01_X(x - 4);
                sprite.attr2 = BUTTON_ATTR2(tile);
                MIi_CpuCopy16(&sprite, SpriteList_Add(ENGINE_SUB, 0), SPRITE_SIZE);
                choice = 1 - choice;
                offset += 8;
            }
            break;
        }
        }
    }
    return 1;
}
