/* Gt2_HandleAcceptance: the other side accepted. Only a connection that waits for the answer to its
 * response becomes connected; any other state is a protocol error. */
#include "../game/datagrams.h"

int Gt2_HandleAcceptance(Gt2Connection *connection) {
    if (connection->state == GT2_STATE_SENT_RESPONSE) goto accepted;

    return Gt2_CloseOnProtocolError(connection) != 0;

accepted:
    connection->state = GT2_STATE_CONNECTED;
    return Gt2_NotifyConnectResult(connection, GT2_SUCCESS, 0, 0) != 0;
}
