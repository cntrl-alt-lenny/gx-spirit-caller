#include "../game/dwc_ap.h"
#include "../game/dwc_ap_scan.h"
#include "../game/dwc_ap_blocks.h"

int DwcAp_GetSelectedKind(void) {
    int result = 0xff;
    unsigned int r = DwcAp_GetState();
    if (r >= 10 && r <= 16) {
        result = gDwcApContext->selectedKind;
    }
    return result;
}
