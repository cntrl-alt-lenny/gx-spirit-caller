#include <nitro/types.h>

#include "../game/dwc_match_keys.h"

s32 DwcMatch_FindFreeKeyId(void) {
    u8 i = 0;
    do {
        if (gDwcMatchKeys[i].id == 0) {
            return (s32)(u8)(i + DWC_KEY_FIRST);
        }
        i = (u8)(i + 1);
    } while (i < DWC_KEY_COUNT);
    return 0;
}
