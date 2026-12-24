#include "../game/ov014_core.h"

/* Adds the pictures of the two buttons: "YES" first if "NO" is chosen, else "NO". The letters are
 * part of BG0. */
int Ov014_AddDialogSprites(YesNoDialog *dialog) {
    int y, bottom, i, tile, top, touched, isNo, offset;
    u32 attr01;

    y = dialog->buttonY + ((SCREEN_HEIGHT - dialog->height) / 2 - 8);
    if (dialog->state == DIALOG_OPEN) {
        isNo = dialog->answer;
        int touchX, touchY;

        top = y + 5;
        Touch_GetPoint(&touchX, &touchY);
        attr01 = ATTR01_Y(y - 2) | ATTR01_64X32;
        i = 0;
        offset = 0;
        bottom = top + DIALOG_BUTTON_HEIGHT;
        for (; i < 2; i++) {
            touched = 0;
            int x;
            Sprite sprite;

            if (isNo != 0) {
                if (IS_ON_NO(touchX, touchY, top, bottom)) {
                    touched = 1;
                }
                tile = 0x68 - offset;
                if (Touch_IsHeldRaw() != 0 && touched != 0) {
                    tile = 0x70;
                }
                x = 156;
            } else {
                if (IS_ON_YES(touchX, touchY, top, bottom)) {
                    touched = 1;
                }
                tile = 0x68 - offset;
                if (Touch_IsHeldRaw() != 0 && touched != 0) {
                    tile = 0x70;
                }
                x = 44;
            }
            sprite.attr01 = attr01 | ATTR01_X(x - 4);
            sprite.attr2 = tile | ATTR2_PRIORITY(1) | ATTR2_PALETTE(1);
            MIi_CpuCopy16(&sprite, SpriteList_Add(ENGINE_SUB, 0), SPRITE_SIZE);
            isNo = 1 - isNo;
            offset += 8;
        }
    }
    return 1;
}
