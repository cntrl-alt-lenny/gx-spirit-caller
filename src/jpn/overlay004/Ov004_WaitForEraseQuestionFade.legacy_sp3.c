#include "ov004_wifi.h"

void Ov004_WaitForEraseQuestionFade(void) {
    if (Ov004_IsFadeOrDelayRunning(UI_TOP)) {
        return;
    }
    if (Ov004_IsFadeOrDelayRunning(UI_BOTTOM)) {
        return;
    }
    Ov004_EnterButtonBar(UI_BAR_NO_YES);
    Ov004_SetScreen(Ov004_WaitForEraseQuestionBar);
}
