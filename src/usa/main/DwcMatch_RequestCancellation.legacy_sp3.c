/* DwcMatch_RequestCancellation: r = DwcMatch_CanCancelMatch(); if !r return 0; DwcMatch_CancelMatch(); return 1.
 * legacy_sp3 tier (1.2/sp4). */
#include "../game/dwc_match.h"
#include "../game/dwc_peers.h"

int DwcMatch_RequestCancellation(void){
    int r = DwcMatch_CanCancelMatch();
    if (!r) {
        return 0;
    }
    DwcMatch_CancelMatch();
    return 1;
}
