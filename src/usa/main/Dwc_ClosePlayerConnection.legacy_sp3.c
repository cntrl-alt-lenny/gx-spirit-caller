/* Dwc_ClosePlayerConnection: close the connection to one player of the match. Return 0, -1 if there
 * is no match or an error is pending, or -2 if there is no connection to that player. */
#include "../game/dwc_session.h"

extern struct Gt2Connection *Dwc_FindPlayerConnection(int playerId);
extern void Gt2_CloseConnectionNow(struct Gt2Connection *connection);

int Dwc_ClosePlayerConnection(int playerId) {
    struct Gt2Connection *connection;

    if (gDwcControl == 0 || Dwc_HasError() != 0
        || (gDwcControl->state != DWC_SESSION_MATCHING
            && gDwcControl->state != DWC_SESSION_MATCHED)) {
        return -1;
    }
    connection = Dwc_FindPlayerConnection(playerId);
    if (connection == 0) {
        return -2;
    }
    Gt2_CloseConnectionNow(connection);
    return 0;
}
