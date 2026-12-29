#include "../game/dwc_ap.h"
#include "../game/dwc_ap_blocks.h"

void *DwcAp_GetWorkBlock(int sel) {
    if (sel & 0x1) {
        return gDwcApContext;
    }
    if (sel & 0x2) {
        return gDwcAp_WorkBlock2;
    }
    if (sel & 0x4) {
        return gDwcApSocketSettings;
    }
    if (sel & 0x8) {
        return gDwcApCallbacks;
    }
    if (sel & 0x10) {
        return gDwcApSearch;
    }
    return 0;
}
