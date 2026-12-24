#include "ov004_wifi.h"

void Ov004_ReadWarpStep3Input(void) {
    if (Ov004_IsKeyPressed(UI_KEY_B)) {
        Ov004_AnswerButtonBar(0);
        return;
    }
    if (Ov004_IsLidClosedInWarpStep3()) {
        Ov004_AnswerButtonBar(0);
    }
}
