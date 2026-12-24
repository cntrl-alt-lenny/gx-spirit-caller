#include "ov004_wifi.h"

void Ov004_CloseTextEntry(void) {
    Ov004_StartDelay(8);
    Ov004_SetScreen(Ov004_CloseTextEntryKeyboard);
}
