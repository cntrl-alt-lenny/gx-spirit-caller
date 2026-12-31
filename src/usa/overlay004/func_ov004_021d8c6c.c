/* Differs from Europe: the buttons answer to the pen on 48 x 18 pixels, in every language. In Europe
 * they are larger, and Cancel is wider still in some languages. */
#include "../game/ov004_core.h"

/* The part of a button that answers to the pen. */
#define TOUCH_WIDTH 48
#define TOUCH_HEIGHT 18

/* Returns 1 as the window closes. With the older game, moving left or right still plays
 * the cursor sound, but confirming and cancelling are silent. */
int Ov004_UpdateDialog(Dialog *dialog) {
    int top = (SCREEN_HEIGHT - dialog->height) / 2 - 8;
    int way = dialog->height + (SCREEN_HEIGHT - dialog->height) / 2 - 8;
    u16 keys = gKeys.pressed;
    int x, y;

    switch (dialog->state) {
    case DIALOG_COMING:
        dialog->timer++;
        REG_DB_BG0OFS = SCROLL_Y(dialog->height - way * dialog->timer / DIALOG_STEPS);
        REG_DB_BG1OFS = SCROLL_Y(dialog->height - way * dialog->timer / DIALOG_STEPS);
        if (dialog->timer >= DIALOG_STEPS) {
            dialog->state = DIALOG_OPEN;
        }
        break;
    case DIALOG_OPEN:
        if ((dialog->flags & DIALOG_BUTTONS) <= DIALOG_AT_ONCE) {
            break;
        }
        if (keys) {
            if ((dialog->flags & DIALOG_BUTTONS) == DIALOG_CANCEL) {
                if (keys & KEY_B) {
                    if (gOv004_Scene.isOldGame == 0) {
                        PLAY_SOUND(SOUND_UNABLE);
                    }
                    dialog->state = DIALOG_GOING;
                }
            } else if (keys & KEY_A) {
                if (gOv004_Scene.isOldGame == 0) {
                    PLAY_SOUND(SOUND_DECIDE);
                }
                dialog->state = DIALOG_GOING;
            } else if ((dialog->flags & DIALOG_BUTTONS) != DIALOG_OK) {
                if (keys & KEY_B) {
                    if (gOv004_Scene.isOldGame == 0) {
                        PLAY_SOUND(SOUND_UNABLE);
                    }
                    dialog->choice = CHOICE_NO;
                    dialog->state = DIALOG_GOING;
                } else if (keys & (KEY_LEFT | KEY_RIGHT)) {
                    PLAY_SOUND(SOUND_CURSOR);
                    dialog->choice = 1 - dialog->choice;
                }
            }
        } else if (Touch_IsHeldRaw() || Touch_IsReleased()) {
            if ((u32)((dialog->flags & DIALOG_BUTTONS) - DIALOG_OK) <= DIALOG_CANCEL - DIALOG_OK) {
                int buttonTop = dialog->buttonY + top + 5;

                Touch_GetPoint(&x, &y);
                if (x >= 128 - TOUCH_WIDTH / 2 && y >= buttonTop && x < 128 + TOUCH_WIDTH / 2
                    && y < buttonTop + TOUCH_HEIGHT) {
                    dialog->isTouched = 1;
                    dialog->choice = CHOICE_YES;
                } else {
                    dialog->isTouched = 0;
                }
            } else {
                int buttonTop = dialog->buttonY + top + 5;

                Touch_GetPoint(&x, &y);
                if (x >= 48 && y >= buttonTop && x < 48 + TOUCH_WIDTH
                    && y < buttonTop + TOUCH_HEIGHT) {
                    dialog->isTouched = 1;
                    dialog->choice = CHOICE_YES;
                } else if (x >= 160 && y >= buttonTop && x < 160 + TOUCH_WIDTH
                    && y < buttonTop + TOUCH_HEIGHT) {
                    dialog->isTouched = 1;
                    dialog->choice = CHOICE_NO;
                } else {
                    dialog->isTouched = 0;
                }
            }
            if (Touch_IsReleased() && dialog->isTouched) {
                if (gOv004_Scene.isOldGame == 0) {
                    PLAY_SOUND(SOUND_DECIDE);
                }
                dialog->state = DIALOG_GOING;
            }
        } else {
            dialog->isTouched = 0;
        }
        break;
    case DIALOG_GOING:
        dialog->timer--;
        REG_DB_BG0OFS = SCROLL_Y(dialog->height - way * dialog->timer / DIALOG_STEPS);
        REG_DB_BG1OFS = SCROLL_Y(dialog->height - way * dialog->timer / DIALOG_STEPS);
        if (dialog->timer <= 0) {
            dialog->state = DIALOG_CLOSED;
            return 1;
        }
        break;
    }
    return 0;
}
