#include "ov004_wifi.h"

void Ov004_ReadAossSearchInput(void) {
    if (Ov004_IsKeyPressed(UI_KEY_B)) {
        Ov004_AnswerButtonBar(UI_BAR_LEFT);
        return;
    }
    if (Ov004_IsLidClosedInAossSearch()) {
        Ov004_AnswerButtonBar(UI_BAR_LEFT);
    }
}
