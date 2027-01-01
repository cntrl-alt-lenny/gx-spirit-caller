#include "ov004_wifi.h"

void Ov004_ReadEraseQuestionInput(void) {
    if (Ov004_IsKeyPressed(UI_KEY_A)) {
        Ov004_AnswerButtonBar(UI_BAR_RIGHT);
    }
    if (Ov004_IsKeyPressed(UI_KEY_B)) {
        Ov004_AnswerButtonBar(UI_BAR_LEFT);
    }
}
