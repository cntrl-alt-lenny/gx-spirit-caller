/* Dwc_EndMatch: leave the match. Return 1 if nobody was connected and it is over, 0 if the
 * connections were closed (Dwc_HandlePeerDisconnect does the rest), or -1 if there is no match
 * or an error is pending. */
#include "game/dwc_session.h"

extern char gDwcOnlineEmptyStatusText[];        /* an empty text */

extern int DwcFriends_SetPresence(int status, char *statusString, char *locationString);
extern void GsNat_FreeNegotiations(void);
struct Gt2Socket;
extern void Gt2_CloseAllConnections(struct Gt2Socket *socket);

int Dwc_EndMatch(void) {
    DwcSession *session;
    int state;

    /* The jumps keep the order of the original. */
    if (gDwcControl == 0) {
        goto noMatch;
    }
    if (Dwc_HasError() != 0) {
        goto noMatch;
    }

    session = gDwcControl;
    state = session->state;
    if (state == DWC_SESSION_MATCHING) {
        goto leave;
    }
    if (state == DWC_SESSION_MATCHED) {
        goto leave;
    }

noMatch:
    return -1;

leave:
    if (session->match.peerCount != 0) {
        goto closeConnections;
    }

    DwcFriends_SetPresence(DWC_PRESENCE_ONLINE, gDwcOnlineEmptyStatusText, 0);
    GsNat_FreeNegotiations();
    Dwc_SetSessionState(DWC_SESSION_ONLINE);
    return 1;

closeConnections:
    session->isClosing = 1;
    Gt2_CloseAllConnections(gDwcControl->socket);
    gDwcControl->isClosing = 0;
    return 0;
}
