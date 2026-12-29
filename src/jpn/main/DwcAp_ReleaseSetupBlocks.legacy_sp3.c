#include "../game/dwc_ap.h"
#include "../game/dwc_ap_blocks.h"

void DwcAp_ReleaseSetupBlocks(void) {
    DwcAp_FreeWorkBlock(8, gDwcApCallbacks, 0xc);
    DwcAp_FreeWorkBlock(0x10, gDwcApSearch, 0xd18);
}
