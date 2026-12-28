#include "../game/datagrams.h"

/* Marks a connection as closed and tells the game: with `connectResult` if it was being opened from
 * here, with `closeReason` if it was open or closing. The game hears nothing of an incoming one
 * that was not open yet. */
int Gt2_CloseAndNotify(Gt2Connection *connection, int connectResult, int closeReason) {
    int state = connection->state;

    if (state < GT2_STATE_CONNECTED) {
        if (connection->isOutgoing != 0) {
            Gt2_MarkConnectionClosed(connection);
            if (Gt2_NotifyConnectResult(connection, connectResult, 0, 0) == 0) {
                return 0;
            }
        } else {
            if (state == GT2_STATE_WAIT_DECISION) {
                connection->isDecisionPending = 1;
            }
            Gt2_MarkConnectionClosed(connection);
        }
    } else {
        if (state != GT2_STATE_CLOSED) {
            Gt2_MarkConnectionClosed(connection);
            if (Gt2_NotifyDisconnect(connection, closeReason) == 0) {
                return 0;
            }
        }
    }
    return 1;
}
