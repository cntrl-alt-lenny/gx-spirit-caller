#include "ov004_wifi.h"

int Ov004_GetTextFlags(void) {
    return gOv004_TextFlags[Ov004_GetLanguage()];
}
