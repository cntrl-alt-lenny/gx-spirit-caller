#include "../game/ov002_dialog.h"
#include "../game/ov002_view.h"

extern int Ov002_IsDialogBlocking(Ov002Dialog *dialog);
extern void Ov002_SetCardTextView(int showText);
extern void Ov002_SetActionMenuActive(Ov002ActionMenu *menu, u16 active);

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
