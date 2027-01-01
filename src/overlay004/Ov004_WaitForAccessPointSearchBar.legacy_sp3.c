#include "ov004_wifi.h"

void Ov004_WaitForAccessPointSearchBar(void) {
    if (Ov004_GetBarResult() == UI_BAR_SLIDING) {
        return;
    }
    Ov004_UnlockButtonBar();
    Ov004_SetScreen(Ov004_RunAccessPointSearch);
}
