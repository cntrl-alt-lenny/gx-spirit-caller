#include "ov004_wifi.h"
#include "ov004_setup_tables.h"

void Ov004_FinishTextEntryQuestion(void) {
    UiTextSetters table = gOv004_TextEntrySetters;
    int index;

    if (Ov004_IsSetupDialogOpen() != 0) {
        return;
    }
    if (gOv004_TextEntry->outcome == 0) {
        gOv004_TextEntry->cursor->attr01 &= ~UI_OAM_MODE_MASK;
        Ov004_SetScreen(Ov004_WaitForTextEntryFade);
        return;
    }
    Ov004_GetScreenArgs(&index, 0);
    table.fn[index](gOv004_TextEntry->text);
    Ov004_SetScreen(Ov004_LeaveTextEntry);
}
