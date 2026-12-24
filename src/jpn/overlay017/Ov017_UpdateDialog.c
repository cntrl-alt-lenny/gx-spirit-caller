#include "../game/ov017_core.h"

/* Moves the dialog down, waits for OK (a key, or the button) and moves it up again; returns 1 when
 * it is gone. */
int Ov017_UpdateDialog(Dialog *dialog) {
    int top = (SCREEN_HEIGHT - dialog->height) / 2 - 8;
    int distance = dialog->height + (SCREEN_HEIGHT - dialog->height) / 2 - 8;
    u16 keys = gKeys.pressed;
    int x, y;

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
        if (dialog->buttons != DIALOG_NO_BUTTON) {
            if (keys != 0) {
                if (dialog->buttons == DIALOG_OK && (keys & (KEY_A | KEY_B))) {
                    dialog->state = DIALOG_GOING;
                    PLAY_SOUND(SOUND_DECIDE);
                }
            } else {
                if (dialog->buttons == DIALOG_OK) {
                    int buttonY = dialog->buttonY + top + 5;

                    Touch_GetReleasePoint(&x, &y);
                    if (IS_ON_OK(x, y, buttonY)) {
                        dialog->touched = 1;
                    } else {
                        dialog->touched = 0;
                    }
                    if (Touch_IsReleased() && dialog->touched) {
                        PLAY_SOUND(SOUND_DECIDE);
                        dialog->state = DIALOG_GOING;
                    }
                }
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
