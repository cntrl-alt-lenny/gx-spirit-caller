#include "ov004_wifi.h"

void Ov004_WaitForChangesSavedFade(void) {
    if (Ov004_IsFading(UI_TOP)) {
        return;
    }
    if (Ov004_IsFading(UI_BOTTOM)) {
        return;
    }
    Ov004_OpenSetupDialog(MSG_CHANGES_SAVED, 5, 1, -1, 0);
    Ov004_SetScreen(Ov004_RunChangesSaved);
}
