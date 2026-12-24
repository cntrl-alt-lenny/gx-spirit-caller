#include "ov004_wifi.h"

void Ov004_WaitForEraseDoneFade(void) {
    if (Ov004_IsFading(UI_BOTTOM)) {
        return;
    }
    Ov004_EnterButtonBar(UI_BAR_OK_2);
    Ov004_SetScreen(Ov004_WaitForEraseDoneBar);
}
