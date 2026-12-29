/* Gt2_CloseConnection: dispatcher. flag==0 sets state 6 and calls the
 * "cancel" path; otherwise, once state reaches 7+, run the teardown
 * sequence. */

#include "../game/datagrams.h"

void Gt2_CloseConnection(Gt2Connection *connection, int flag) {
    if (flag != 0) {
        if (connection->state >= GT2_STATE_CLOSED) {
            return;
        }

        Gt2_MarkConnectionClosed(connection);
        Gt2_NotifyPeerOfDisconnect(connection);
        Gt2_NotifyDisconnect(connection, GT2_CLOSED_HERE);
        Gt2_TryRemoveConnection(connection);
        return;
    }

    connection->state = GT2_STATE_CLOSING;
    Gt2_SendCloseRequest(connection);
}
