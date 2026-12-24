#include "ov004_wifi.h"

void Ov004_CloseSlotSettings(void) {
    Ov004_LockScrollBar();
    Ov004_StartDelay(8);
    Ov004_SetScreen(Ov004_FadeOutSlotSettings);
}
