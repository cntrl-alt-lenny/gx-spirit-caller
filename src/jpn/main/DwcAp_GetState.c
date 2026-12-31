#include "../game/dwc_ap.h"
#include "../game/dwc_ap_blocks.h"

unsigned int DwcAp_GetState(void) {
    return gDwcApContext->currentState;
}
