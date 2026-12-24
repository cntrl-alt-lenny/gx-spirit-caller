#include "ov004_wifi.h"

void Ov004_ReadMoveWaitInput(void) {
    if (Ov004_IsKeyPressed(UI_KEY_B)) {
        Ov004_AnswerButtonBar(0);
        return;
    }
    if (Ov004_IsLidClosedInMoveWait()) {
        Ov004_AnswerButtonBar(0);
    }
}
