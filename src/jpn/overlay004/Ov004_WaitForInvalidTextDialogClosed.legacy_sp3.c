#include "ov004_wifi.h"

void Ov004_WaitForInvalidTextDialogClosed(void) {
    if (Ov004_IsSetupDialogOpen()) {
        return;
    }
    gOv004_TextEntry->cursor->attr01 &= 0xc1fffcff;
    Ov004_SetScreen(Ov004_WaitForTextEntryFade);
}
