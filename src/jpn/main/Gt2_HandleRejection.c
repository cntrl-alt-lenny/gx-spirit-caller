/* Gt2_HandleRejection: the other side rejected the connection. Confirms the close and gives the
 * game the other side's message; only valid while waiting for the answer to the response. */
#include "../game/datagrams.h"

int Gt2_HandleRejection(Gt2Connection *connection, void *message, int size) {
    if (connection->state != GT2_STATE_SENT_RESPONSE) {
        return Gt2_CloseOnProtocolError(connection) != 0;
    }
    Gt2_MarkConnectionClosed(connection);
    if (Gt2_NotifyPeerOfDisconnect(connection) == 0) {
        return 0;
    }
    return Gt2_NotifyConnectResult(connection, GT2_REJECTED, message, size) != 0;
}
