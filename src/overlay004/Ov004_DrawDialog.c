#include "game/ov004_core.h"

extern void MTX_SetScale22_(int *matrix, int scaleX, int scaleY);     /* the inverse of a scale */
#define WIDE_MATRIX 31
#define FX_WIDER 0xbbb                          /* the inverse of 76 / 56 */
#define ATTR01_DOUBLE_SIZE 0x300                /* turned or scaled, twice the area */
/* Where the button's picture starts in the sprite tiles, in bytes; 0 is the one not chosen. */
#define BUTTON_CHOSEN 0x400
#define BUTTON_PRESSED 0x800

/* Draws the buttons. With "Yes" and "No" the one that is chosen has other colours. */
int Ov004_DrawDialog(Dialog *dialog) {
    int touchX, touchY;
    Sprite sprite;
    int matrix[4];
    int top, x, i, choice, isTouched, width, isWide, picture;
    u32 attr01;
    int y = dialog->buttonY + ((SCREEN_HEIGHT - dialog->height) / 2 - 8);

    width = DIALOG_BUTTON_WIDTH;
    if (dialog->state == DIALOG_OPEN) {
        int buttons = dialog->flags & DIALOG_BUTTONS;

        choice = dialog->choice;
        if ((u32)(buttons - DIALOG_OK) <= DIALOG_CANCEL - DIALOG_OK) {
            if (buttons == DIALOG_CANCEL && gSave.language > LANGUAGE_ENGLISH) {
                isWide = 1;
            } else {
                isWide = 0;
            }
            if (isWide) {
                width = DIALOG_WIDE_BUTTON_WIDTH;
            }
            x = 128 - width / 2;
            top = y + 5;
            Touch_GetPoint(&touchX, &touchY);
            isTouched = 0;
            if (touchX >= x && touchY >= top && touchX < x + width && touchY < top + 24) {
                isTouched = 1;
            }
            picture = BUTTON_CHOSEN;
            if (Touch_IsHeldRaw() && isTouched) {
                picture = BUTTON_PRESSED;
            }
            sprite.attr01 = ATTR01_X(x - 4) | (ATTR01_Y(y - 2) | ATTR01_64X32);
            sprite.attr2 = (picture / 128) | ATTR2_PRIORITY(1);
            if (isWide) {
                char *affine;

                MTX_SetScale22_(matrix, FX_WIDER, FX(1));
                affine = SpriteList_GetAffine(ENGINE_SUB, WIDE_MATRIX);
                *(u16 *)(affine + 6) = matrix[0] >> 4;
                *(u16 *)(affine + 14) = matrix[1] >> 4;
                *(u16 *)(affine + 22) = matrix[2] >> 4;
                *(u16 *)(affine + 30) = matrix[3] >> 4;
                sprite.attr01 = (sprite.attr01 & ~(ATTR01_X(0x1ff) | ATTR01_Y(0xff))) |
                                ATTR01_Y(y - 18) | ATTR01_X(64);
                sprite.attr01 = (sprite.attr01 & ~ATTR01_CORNER_MASK) | ATTR01_DOUBLE_SIZE |
                                (WIDE_MATRIX << 25);
            }
            MIi_CpuCopy16(&sprite, SpriteList_Add(ENGINE_SUB, 0), SPRITE_SIZE);
        } else if (buttons == DIALOG_YES_NO) {
            top = y + 5;
            Touch_GetPoint(&touchX, &touchY);
            attr01 = ATTR01_Y(y - 2) | ATTR01_64X32;
            i = 0;
            do {
                width = 0;      /* here: whether the stylus is on the button */
                if (choice) {
                    if (touchX >= 160 && touchY >= top && touchX < 160 + 56 && touchY < top + 24) {
                        width = 1;
                    }
                    /* The first button drawn, the chosen one, gets 0x400, the other one 0. */
                    picture = BUTTON_CHOSEN - (i * 2048) / 2;
                    if (Touch_IsHeldRaw() && width) {
                        picture = BUTTON_PRESSED;
                    }
                    x = 156;
                } else {
                    if (touchX >= 48 && touchY >= top && touchX < 48 + 56 && touchY < top + 24) {
                        width = 1;
                    }
                    picture = BUTTON_CHOSEN - (i * 2048) / 2;
                    if (Touch_IsHeldRaw() && width) {
                        picture = BUTTON_PRESSED;
                    }
                    x = 44;
                }
                sprite.attr01 = attr01 | ATTR01_X(x - 4);
                sprite.attr2 = (picture / 128) | ATTR2_PRIORITY(1);
                MIi_CpuCopy16(&sprite, SpriteList_Add(ENGINE_SUB, 0), SPRITE_SIZE);
                choice = 1 - choice;
                i++;
            } while (i < 2);
        }
    }
    return 1;
}
