#include "../game/ov002_dialog.h"

void Ov002_UpdateDialogButton(Ov002DialogButton *button) {
    if (button->active == 0) {
        return;
    }
    button->highlight = 0;
    if (button->label >= DIALOG_PREVIOUS) {
        if (button->pressTicks == DIALOG_PRESS_TICKS) {
            button->pressTicks = 0;
        }
    }
    if (button->pressTicks == 0) {
        return;
    }
    button->pressTicks = (button->pressTicks + 1) % (DIALOG_PRESS_TICKS + 1);
}
