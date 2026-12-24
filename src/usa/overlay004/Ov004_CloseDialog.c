#include "../game/ov004_core.h"

void Ov004_CloseDialog(Dialog *dialog) {
    if ((dialog->flags & DIALOG_BUTTONS) != DIALOG_AT_ONCE) {
        dialog->state = DIALOG_GOING;
        return;
    }
    dialog->state = DIALOG_CLOSED;
    REG_DB_BG0OFS = SCROLL_Y(dialog->height);
    REG_DB_BG1OFS = SCROLL_Y(dialog->height);
}
