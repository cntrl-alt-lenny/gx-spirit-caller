#include "../game/datagrams.h"

/* The other side closes the connection: confirm it and close it here. */
int Gt2_HandleCloseRequest(Gt2Connection *connection) {
    int reason;

    if (Gt2_NotifyPeerOfDisconnect(connection) == 0) {
        return 0;
    }
    reason = connection->state == GT2_STATE_CLOSING ? GT2_CLOSED_HERE : GT2_CLOSED_THERE;
    if (Gt2_CloseAndNotify(connection, GT2_REJECTED, reason) == 0) {
        return 0;
    } else {
        return 1;
    }
}
