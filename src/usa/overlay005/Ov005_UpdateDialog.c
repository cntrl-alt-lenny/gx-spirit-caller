#include "../game/ov005_local.h"

#define SCROLL_TO_STEP() \
    REG_DB_BG0OFS = SCROLL_Y(dialog->height - distance * dialog->step / DIALOG_STEPS); \
    REG_DB_BG1OFS = SCROLL_Y(dialog->height - distance * dialog->step / DIALOG_STEPS)

/* Moves the window down, waits for an answer (keys, or a touch) and moves it up again. */
int Ov005_UpdateDialog(Dialog *dialog) {
    int x, y, buttonY;
    int top = (SCREEN_HEIGHT - dialog->height) / 2 - 8;
    int distance = dialog->height + (SCREEN_HEIGHT - dialog->height) / 2 - 8;
    u16 keys = gKeys.pressed;

    switch (dialog->state) {
    case DIALOG_COMING:
        dialog->step++;
        SCROLL_TO_STEP();
        if (dialog->step >= DIALOG_STEPS) {
            dialog->state = DIALOG_OPEN;
        }
        break;
    case DIALOG_OPEN:
        if (keys) {
            switch (dialog->flags & DIALOG_BUTTONS) {
            case DIALOG_OK:
                if (keys & (KEY_A | KEY_B)) {
                    dialog->state = DIALOG_GOING;
                    PLAY_SOUND(SOUND_DECIDE);
                }
                break;
            case DIALOG_YES_NO:
                if (keys & KEY_A) {
                    PLAY_SOUND(SOUND_DECIDE);
                    dialog->state = DIALOG_GOING;
                } else if (keys & KEY_B) {
                    PLAY_SOUND(SOUND_UNABLE);
                    dialog->choice = CHOICE_NO;
                    dialog->state = DIALOG_GOING;
                } else if (keys & (KEY_LEFT | KEY_RIGHT)) {
                    PLAY_SOUND(SOUND_CURSOR);
                    dialog->choice = 1 - dialog->choice;
                }
                break;
            }
        } else {
            Touch_GetPoint(&x, &y);
            switch (dialog->flags & DIALOG_BUTTONS) {
            case DIALOG_OK:
                buttonY = dialog->buttonY + top + 5;
                if (IS_ON_OK(x, y, buttonY)) {
                    dialog->isTouched = 1;
                } else {
                    dialog->isTouched = 0;
                }
                if (Touch_IsReleased() && dialog->isTouched) {
                    dialog->state = DIALOG_GOING;
                    PLAY_SOUND(SOUND_DECIDE);
                }
                break;
            case DIALOG_YES_NO: {
                int buttonY = dialog->buttonY + top + 5;

                if (IS_ON_YES(x, y, buttonY)) {
                    dialog->isTouched = 1;
                    dialog->choice = CHOICE_YES;
                } else if (IS_ON_NO(x, y, buttonY)) {
                    dialog->isTouched = 1;
                    dialog->choice = CHOICE_NO;
                } else {
                    dialog->isTouched = 0;
                }
                if (Touch_IsReleased() && dialog->isTouched) {
                    PLAY_SOUND(SOUND_DECIDE);
                    dialog->state = DIALOG_GOING;
                }
                break;
            }
            }
        }
        break;
    case DIALOG_GOING:
        dialog->step--;
        SCROLL_TO_STEP();
        if (dialog->step <= 0) {
            return 1;
        }
        break;
    }
    return 0;
}
