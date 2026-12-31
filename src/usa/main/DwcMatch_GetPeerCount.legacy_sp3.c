/* DwcMatch_GetPeerCount: f13-byte sibling of DwcMatch_GetMaskedPeerCount. legacy_sp3 tier (1.2/sp4). */
#include "../game/dwc_match.h"
#include "../game/dwc_peers.h"

int DwcMatch_GetPeerCount(void){
    if (!DwcMatch_GetWork()) {
        return 0;
    }
    return ((unsigned char *)DwcMatch_GetWork())[13];
}
