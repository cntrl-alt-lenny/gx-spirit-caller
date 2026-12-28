#include "../game/datagrams.h"

/* Gives up a connection that has not opened in time: connectTimeout for one started here, a minute
 * for one started by the other side, unless it only waits for the game's decision. */
int Gt2_CheckConnectTimeout(Gt2Connection *connection, unsigned int now) {
    int expired;

    if (connection->state < GT2_STATE_CONNECTED) {
        expired = 0;
        if (connection->isOutgoing != 0) {
            if (connection->connectTimeout != 0
                && now - connection->startTime > (unsigned int)connection->connectTimeout) {
                expired = 1;
            }
        } else if (connection->state < GT2_STATE_WAIT_DECISION
                   && now - connection->startTime > 60000) {
            expired = 1;
        }
        if (expired) {
            Gt2_NotifyPeerOfDisconnect(connection);
            Gt2_MarkConnectionClosed(connection);
            if (Gt2_NotifyConnectResult(connection, GT2_TIMED_OUT, 0, 0) == 0) {
                return 0;
            }
        }
    }
    return 1;
}
