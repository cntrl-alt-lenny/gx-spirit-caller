#include "ov004_wifi.h"

void Ov004_ReadTestFailedInput(void) {
    if (Ov004_IsKeyPressed(UI_KEY_A)) {
        Ov004_AnswerButtonBar(UI_BAR_LEFT);
    }
}
