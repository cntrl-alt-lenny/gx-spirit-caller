#include "game/dwc_peers.h"
#include "game/dwc_match.h"

/* Gives up on a peer (DwcMatch_RecoverPeerFailure), unless the connections are being dropped
 * anyway: then returns 2, the closeState. */
int DwcMatch_RecoverPeerUnlessClosing(int profileId) {
    int closeState = DWC_MATCH->closeState;

    if (closeState == 2) {
        return closeState;
    }
    return DwcMatch_RecoverPeerFailure(profileId);
}
