#include "../game/dwc_ap_scan.h"
#include "../game/dwc_ap_blocks.h"

void DwcAp_StoreSelectedKind(unsigned int kind) {
    gDwcApContext->selectedKind = (unsigned char)DwcAp_NormaliseNetworkKind(kind);
}
