/* Dwc_EndMatch: leave the match. Return 1 if nobody was connected and it is over, 0 if the
 * connections were closed (Dwc_HandlePeerDisconnect does the rest), or -1 if there is no match
 * or an error is pending. */
#include "game/dwc_service_data.h"
#include "game/dwc_connections.h"
#include "game/dwc_friends.h"
#include "game/nat_session.h"
#include "game/dwc_session.h"

struct Gt2Socket;

int Dwc_EndMatch(void) {
    DwcSession *session;

    /* session is set inside the test: set after it, the pointer would be loaded a second time. */
    if (gDwcControl == 0 || Dwc_HasError() != 0
        || ((session = gDwcControl)->state != DWC_SESSION_MATCHING
            && session->state != DWC_SESSION_MATCHED)) {
        return -1;
    }

    if (session->match.peerCount == 0) {
        DwcFriends_SetPresence(DWC_PRESENCE_ONLINE, gDwcOnlineEmptyStatusText, 0);
        GsNat_FreeNegotiations();
        Dwc_SetSessionState(DWC_SESSION_ONLINE);
        return 1;
    }

    session->isClosing = 1;
    Gt2_CloseAllConnections(gDwcControl->socket);
    gDwcControl->isClosing = 0;
    return 0;
}
