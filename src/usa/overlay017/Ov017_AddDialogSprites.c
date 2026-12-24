#include "../game/ov017_core.h"

/* Adds the picture of the OK button; the letters are part of BG0. */
int Ov017_AddDialogSprites(Dialog *dialog) {
    int x, y;
    Sprite sprite;
    int top = (SCREEN_HEIGHT - dialog->height) / 2 - 8;
    int button = dialog->buttonY + top;

    switch (dialog->state) {
    case DIALOG_OPEN:
        if (dialog->buttons == DIALOG_OK) {
            int buttonY = button + 5;
            int touched = 0;
            int tile;

            Touch_GetPoint(&x, &y);
            if (IS_ON_OK(x, y, buttonY)) {
                touched = 1;
            }
            tile = 0x26c;
            if (Touch_IsHeldRaw() && touched) {
                tile = 0x274;
            }
            sprite.attr01 = ATTR01_Y(button - 2) | (ATTR01_64X32 | ATTR01_X(97));
            sprite.attr2 = tile | ATTR2_PRIORITY(1) | ATTR2_PALETTE(5);
            MIi_CpuCopy16(&sprite, SpriteList_Add(ENGINE_SUB, 0), SPRITE_SIZE);
        }
        break;
    }
    return 1;
}
