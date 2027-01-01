#include "ov004_wifi.h"

void Ov004_ReadUsbGrantInput(void) {
    if (Ov004_IsKeyPressed(UI_KEY_B)) {
        Ov004_AnswerButtonBar(UI_BAR_LEFT);
        return;
    }
    if (Ov004_IsLidClosed()) {
        Ov004_AnswerButtonBar(UI_BAR_LEFT);
    }
}
