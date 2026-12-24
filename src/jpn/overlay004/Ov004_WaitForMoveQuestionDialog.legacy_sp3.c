#include "ov004_wifi.h"

void Ov004_WaitForMoveQuestionDialog(void) {
    if (Ov004_GetSetupDialogAnswer() == -2) {
        return;
    }
    Ov004_SetScreen(Ov004_RunMoveQuestion);
}
