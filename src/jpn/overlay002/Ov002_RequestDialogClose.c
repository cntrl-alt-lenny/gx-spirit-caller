#include "game/ov002_dialog.h"

extern int Ov002_IsDialogBlocking(Ov002Dialog *dialog);
extern void Ov002_SetCardTextView(int showText);
extern void Ov002_SetActionMenuActive(char *menu, int active);

extern char data_ov002_022d0e4c[];
extern char data_ov002_022d19bc[];

void Ov002_RequestDialogClose(Ov002Dialog *dialog) {
    dialog->closing = 1;
    if (Ov002_IsDialogBlocking(dialog) != 0) {
        int delay = *(int *)(data_ov002_022d0e4c + 0xd4);
        if (delay < DIALOG_INPUT_DELAY) {
            delay = DIALOG_INPUT_DELAY;
        }
        *(int *)(data_ov002_022d0e4c + 0xd4) = delay;
    }
    if (*(int *)(data_ov002_022d0e4c + 0xc8) != 0) {
        Ov002_SetCardTextView(0);
    }
    Ov002_SetActionMenuActive(data_ov002_022d19bc, 0);
}
