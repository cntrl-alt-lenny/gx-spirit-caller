#include "../game/dwc_session.h"

extern int Dwc_HasPlayerConnection(int playerId);

/* Is that player in the match, with a connection to this console? */
int Dwc_IsPlayerConnected(int playerId) {
    DwcSession *session = gDwcControl;

    if (session == 0) {
        return 0;
    }
    if ((session->match.playerMask & (1 << playerId)) == 0) {
        return 0;
    }
    return Dwc_HasPlayerConnection(playerId);
}
