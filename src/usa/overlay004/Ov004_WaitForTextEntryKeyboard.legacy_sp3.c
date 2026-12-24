#include "ov004_wifi.h"

void Ov004_WaitForTextEntryKeyboard(void) {
    if (Ov004_GetTypedKey() == 0xff) {
        return;
    }
    Ov004_SetScreen(Ov004_RunTextEntry);
}
