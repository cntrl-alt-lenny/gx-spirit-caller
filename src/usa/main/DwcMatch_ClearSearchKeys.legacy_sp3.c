#include "../game/dwc_search.h"
#include "../game/dwc_status.h"
#include <nitro/mi.h>

#include "../game/dwc_match_keys.h"

void DwcMatch_ClearSearchKeys(void) {
    int i;
    DwcMatchKey *slot = gDwcMatchKeys;
    for (i = 0; i < DWC_KEY_COUNT; i++) {
        if (slot->name != 0) {
            Dwc_FreeMemory(4, slot->name, 0);
        }
        slot++;
    }
    Fill32(0, gDwcMatchKeys, sizeof(gDwcMatchKeys));
}
