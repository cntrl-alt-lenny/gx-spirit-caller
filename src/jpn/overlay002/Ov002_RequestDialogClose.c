#include "../game/ov002_dialog.h"
#include "../game/ov002_view.h"

/* Also closes the card text and the action menu. A blocking dialog stops input for a while. */
void Ov002_RequestDialogClose(Ov002Dialog *dialog) {
    dialog->closing = 1;
    if (Ov002_IsDialogBlocking(dialog) != 0) {
        int delay = gOv002_DuelScene.inputDelay;

        if (delay < DIALOG_INPUT_DELAY) {
            delay = DIALOG_INPUT_DELAY;
        }
        gOv002_DuelScene.inputDelay = delay;
    }
    if (gOv002_DuelScene.cardText != 0) {
        Ov002_SetCardTextView(0);
    }
    Ov002_SetActionMenuActive(&gOv002_ActionMenu, 0);
}
