#include "ov004_wifi.h"

/* Returns FALSE if language and options do not fit together. */
BOOL Ov004_SetOptions(int language, u32 options) {
    gOv004_Language = language;
    *(u32 *)&gOv004_Options = options;
    if (language < 0 || language > LANGUAGE_SPANISH) {
        return FALSE;
    }
    if (gOv004_Options.startMode > START_CONNECTIONS) {
        return FALSE;
    }
    if (language != LANGUAGE_JAPANESE && ((options >> 4) & OPTION_JAPANESE)) {
        return FALSE;
    }
    if (language == LANGUAGE_JAPANESE && !((*(u32 *)&gOv004_Options >> 4) & OPTION_JAPANESE)) {
        return FALSE;
    }
    return TRUE;
}
