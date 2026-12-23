#include "../game/ov009_core.h"

/* Opens the dialog with one of its messages, DIALOG_PRICE and so on. */
int Ov009_OpenDialog(Dialog *dialog, u32 message) {
    MIi_CpuClearFast(0, &gOv009_Dialog, sizeof(Dialog));
    MIi_CpuClearFast(0, G2S_GetBG0ScrPtr(), 0x400);
    MIi_CpuClearFast(0, G2S_GetBG1ScrPtr(), 0x400);
    dialog->answer = 0;
    dialog->choice = CHOICE_YES;
    switch (message) {
    case DIALOG_PRICE:
        if (data_02104e6c.points >= gOv009_Keypad.price) {
            Ov009_LayOutDialog(dialog, DIALOG_YES_NO, TEXT_PRICE);
        } else {
            Ov009_LayOutDialog(dialog, DIALOG_OK, TEXT_TOO_EXPENSIVE);
            dialog->choice = CHOICE_NO;
        }
        break;
    case DIALOG_NOT_AVAILABLE:
        Ov009_LayOutDialog(dialog, DIALOG_OK, TEXT_NOT_AVAILABLE);
        break;
    case DIALOG_CHECKING:
        Ov009_LayOutDialog(dialog, DIALOG_NO_BUTTON, TEXT_CHECKING);
        break;
    case DIALOG_ACQUIRED:
        Ov009_LayOutDialog(dialog, DIALOG_OK, TEXT_ACQUIRED);
        break;
    }
    func_02005ec4();
    return 1;
}
