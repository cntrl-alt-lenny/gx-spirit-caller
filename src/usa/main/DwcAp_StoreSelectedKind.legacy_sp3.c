#include "../game/dwc_session.h"

extern DwcApContext *gDwcApContext;
extern unsigned int DwcAp_NormaliseNetworkKind(unsigned int x);

void DwcAp_StoreSelectedKind(unsigned int kind) {
    gDwcApContext->selectedKind = (unsigned char)DwcAp_NormaliseNetworkKind(kind);
}
