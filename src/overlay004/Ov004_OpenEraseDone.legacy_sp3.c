#include "ov004_wifi.h"

void Ov004_OpenEraseDone(void) {
    Ov004_LoadEraseDone();
    Ov004_ShowMessage(MSG_ERASE_ALL_DONE);
    Ov004_EraseAllSettings();
    Ov004_SetScreen(Ov004_FadeInEraseDone);
}
