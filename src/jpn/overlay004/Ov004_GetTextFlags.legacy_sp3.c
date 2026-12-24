#include "ov004_wifi.h"

extern int gOv004_TextFlags[];

/* Text is centred from left to right; Japanese also from top to bottom. */
int Ov004_GetTextFlags(void) {
    return gOv004_TextFlags[Ov004_GetLanguage()];
}
