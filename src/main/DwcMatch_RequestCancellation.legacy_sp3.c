/* Cancels the matching if it can still be cancelled. 1 if so. */
#include "game/dwc_match.h"
#include "game/dwc_peers.h"

int DwcMatch_RequestCancellation(void){
    int r = DwcMatch_CanCancelMatch();
    if (!r) {
        return 0;
    }
    DwcMatch_CancelMatch();
    return 1;
}
