#include "../game/ov019_core.h"

/* Adds the picture of the OK button; the letters are part of BG0. */
int Ov019_AddDialogSprites(Dialog *dialog) {
    int top = (SCREEN_HEIGHT - dialog->height) / 2 - 8;
    int button = dialog->buttonY + top;
    int x, y;
    int buttonY;
    int touched;
    int tile;
    Sprite sprite;

    switch (dialog->state) {
    case DIALOG_OPEN:
        if (dialog->buttons == DIALOG_OK) {
            buttonY = button + 5;
            touched = 0;
            Touch_GetPoint(&x, &y);
            if (IS_ON_OK(x, y, buttonY)) {
                touched = 1;
            }
            tile = 0x338;
            if (Touch_IsHeldRaw() != 0 && touched != 0) {
                tile = 0x340;
            }
            sprite.attr01 = ATTR01_64X32 | ATTR01_X(97) | ATTR01_Y(button - 2);
            sprite.attr2 = tile | ATTR2_PRIORITY(1) | ATTR2_PALETTE(1);
            MIi_CpuCopy16(&sprite, SpriteList_Add(ENGINE_SUB, 0), SPRITE_SIZE);
        }
    }
    return 1;
}
