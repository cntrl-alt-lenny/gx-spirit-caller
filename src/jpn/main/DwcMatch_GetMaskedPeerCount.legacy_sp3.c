/* DwcMatch_GetMaskedPeerCount: if DwcMatch_GetWork() is null return 0, else return its f14 byte
 * (re-calls the accessor). legacy_sp3 tier (1.2/sp4). */
#include "../game/dwc_match.h"
#include "../game/dwc_peers.h"

int DwcMatch_GetMaskedPeerCount(void){
    if (!DwcMatch_GetWork()) {
        return 0;
    }
    return ((unsigned char *)DwcMatch_GetWork())[14];
}
