#include "../game/dwc_ap.h"
#include "../game/dwc_ap_blocks.h"

int DwcAp_GetErrorCode(void) {
    return gDwcApContext->error;
}
