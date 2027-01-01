#include "ov004_wifi.h"

void Ov004_ReadSystemInfoInput(void) {
    if (Ov004_IsKeyPressed(UI_KEY_B) == 0) {
        return;
    }
    Ov004_AnswerButtonBar(UI_BAR_LEFT);
}
