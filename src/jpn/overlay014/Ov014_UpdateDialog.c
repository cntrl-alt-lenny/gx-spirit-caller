#include "../game/ov014_core.h"

/* Moves the dialog down, waits for an answer (keys, or a touch) and moves it up again; returns 1
 * when it is gone. */
int Ov014_UpdateDialog(YesNoDialog *dialog) {
    int top = (SCREEN_HEIGHT - dialog->height) / 2 - 8;
    int distance = dialog->height + (SCREEN_HEIGHT - dialog->height) / 2 - 8;
    u16 keys = data_02104acc.pressed;
    int x, y, buttonY;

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
        if (keys != 0) {
            if (keys & KEY_A) {
                PLAY_SOUND(SOUND_DECIDE);
                dialog->state = DIALOG_GOING;
            } else if (keys & KEY_B) {
                PLAY_SOUND(SOUND_UNABLE);
                dialog->answer = ANSWER_NO;
                dialog->state = DIALOG_GOING;
            } else if (keys & (KEY_LEFT | KEY_RIGHT)) {
                PLAY_SOUND(SOUND_CURSOR);
                dialog->answer = 1 - dialog->answer;
            }
        } else {
            buttonY = dialog->buttonY + top + 5;
            func_020060f4(&x, &y);
            if (IS_ON_YES(x, y, buttonY, buttonY + DIALOG_BUTTON_HEIGHT)) {
                dialog->touched = 1;
                dialog->answer = ANSWER_YES;
            } else if (IS_ON_NO(x, y, buttonY, buttonY + DIALOG_BUTTON_HEIGHT)) {
                dialog->touched = 1;
                dialog->answer = ANSWER_NO;
            } else {
                dialog->touched = 0;
            }
            if (func_02006160() != 0 && dialog->touched != 0) {
                PLAY_SOUND(SOUND_DECIDE);
                dialog->state = DIALOG_GOING;
            }
        }
        break;
    case DIALOG_GOING:
        dialog->step--;
        REG_DB_BG0OFS = SCROLL_Y(dialog->height - distance * dialog->step / DIALOG_STEPS);
        REG_DB_BG1OFS = SCROLL_Y(dialog->height - distance * dialog->step / DIALOG_STEPS);
        if (dialog->step <= 0) {
            return 1;
        }
        break;
    }
    return 0;
}
