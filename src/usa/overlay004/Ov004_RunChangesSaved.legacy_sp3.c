#include "ov004_wifi.h"

void Ov004_RunChangesSaved(void) {
    Ov004_ReadChangesSavedInput();
    Ov004_UpdateChangesSaved();
    if (Ov004_IsSetupDialogOpen() != 0) {
        return;
    }
    Ov004_SetScreen(Ov004_FadeOutChangesSaved);
}
