#include "../game/ov016_core.h"

/* Moves the dialog down, waits for an answer (a key, or a button) and moves it up again; returns 1
 * when it is gone. One without buttons stays open. */
int Ov016_UpdateDialog(Dialog *dialog) {
    int top = (SCREEN_HEIGHT - dialog->height) / 2 - 8;
    int distance = dialog->height + (SCREEN_HEIGHT - dialog->height) / 2 - 8;
    u16 keys = gKeys.pressed;
    int x, y;
    int buttonY;

    switch (dialog->state) {
    case DIALOG_COMING:
        dialog->step++;
        REG_DB_BG0OFS = SCROLL_Y(dialog->height - distance * dialog->step / DIALOG_STEPS);
        REG_DB_BG1OFS = SCROLL_Y(dialog->height - distance * dialog->step / DIALOG_STEPS);
        if (dialog->step >= DIALOG_STEPS) {
            dialog->state = DIALOG_OPEN;
        }
        break;
    case DIALOG_OPEN:
        if (dialog->buttons == DIALOG_NO_BUTTON) {
            break;
        }
        if (keys != 0) {
            switch (dialog->buttons) {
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
            switch (dialog->buttons) {
            case DIALOG_OK:
                buttonY = dialog->buttonY + top + 5;
                Touch_GetReleasePoint(&x, &y);
                if (IS_ON_OK(x, y, buttonY)) {
                    dialog->touched = 1;
                } else {
                    dialog->touched = 0;
                }
                if (Touch_IsReleased() != 0 && dialog->touched != 0) {
                    PLAY_SOUND(SOUND_DECIDE);
                    dialog->state = DIALOG_GOING;
                }
                break;
            case DIALOG_YES_NO:
                buttonY = dialog->buttonY + top + 5;
                Touch_GetPoint(&x, &y);
                if (IS_ON_YES(x, y, buttonY)) {
                    dialog->touched = 1;
                    dialog->choice = CHOICE_YES;
                } else if (IS_ON_NO(x, y, buttonY)) {
                    dialog->touched = 1;
                    dialog->choice = CHOICE_NO;
                } else {
                    dialog->touched = 0;
                }
                if (Touch_IsReleased() != 0 && dialog->touched != 0) {
                    PLAY_SOUND(SOUND_DECIDE);
                    dialog->state = DIALOG_GOING;
                }
                break;
            }
        }
        break;
    case DIALOG_GOING:
        dialog->step--;
        REG_DB_BG0OFS = SCROLL_Y(dialog->height - distance * dialog->step / DIALOG_STEPS);
        REG_DB_BG1OFS = SCROLL_Y(dialog->height - distance * dialog->step / DIALOG_STEPS);
        if (dialog->step <= 0) {
            dialog->state = DIALOG_COMING;
            dialog->step = 0;
            return 1;
        }
        break;
    }
    return 0;
}
