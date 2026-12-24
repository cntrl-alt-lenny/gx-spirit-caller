#include "../game/ov016_core.h"

/* The pictures of a button, 64 x 32 pixels each. The first two are for YES and NO: the plain one,
 * and the one with the frame, which is also that of OK. */
#define BUTTON_TILE 620
#define BUTTON_TILE_TOUCHED 628
#define BUTTON_TILES 8

/* Adds the pictures of the buttons; the letters are part of BG0. */
int Ov016_AddDialogSprites(Dialog *dialog) {
    int x, y;
    Sprite sprite;
    int button = dialog->buttonY + ((SCREEN_HEIGHT - dialog->height) / 2 - 8);

    if (dialog->state == DIALOG_OPEN) {
        switch (dialog->buttons) {
        case DIALOG_OK: {
            int buttonY = button + 5;
            int touched = 0;
            int tile;

            Touch_GetPoint(&x, &y);
            if (IS_ON_OK(x, y, buttonY)) {
                touched = 1;
            }
            tile = BUTTON_TILE;
            if (Touch_IsHeldRaw() && touched) {
                tile = BUTTON_TILE_TOUCHED;
            }
            sprite.attr01 = ATTR01_Y(button - 2) | (ATTR01_64X32 | ATTR01_X(97));
            sprite.attr2 = tile | ATTR2_PRIORITY(1);
            MIi_CpuCopy16(&sprite, SpriteList_Add(ENGINE_SUB, 0), SPRITE_SIZE);
            break;
        }
        case DIALOG_YES_NO: {
            int i;
            int choice = dialog->choice;
            int back;
            int touched;
            int buttonY = button + 5;

            Touch_GetPoint(&x, &y);
            /* The chosen button first, then the other one with the picture before. */
            for (i = 0, back = 0; i < 2; i++) {
                int tile;
                int left;

                touched = 0;
                if (choice) {
                    if (IS_ON_NO(x, y, buttonY)) {
                        touched = 1;
                    }
                    tile = BUTTON_TILE - back;
                    if (Touch_IsHeldRaw() && touched) {
                        tile = BUTTON_TILE_TOUCHED;
                    }
                    left = 156;
                } else {
                    if (IS_ON_YES(x, y, buttonY)) {
                        touched = 1;
                    }
                    tile = BUTTON_TILE - back;
                    if (Touch_IsHeldRaw() && touched) {
                        tile = BUTTON_TILE_TOUCHED;
                    }
                    left = 44;
                }
                sprite.attr01 = ATTR01_Y(button - 2) | ATTR01_64X32 | ATTR01_X((u32)(left - 4));
                sprite.attr2 = tile | ATTR2_PRIORITY(1);
                MIi_CpuCopy16(&sprite, SpriteList_Add(ENGINE_SUB, 0), SPRITE_SIZE);
                choice = 1 - choice;
                back += BUTTON_TILES;
            }
            break;
        }
        }
    }
    return 1;
}
