#include "../game/datagrams.h"

extern char gGt2CallbackFileName[];
extern char gGt2CallbackConnectionAssertText[];

int Gt2_NotifyDisconnect(Gt2Connection *connection, int reason) {
    if (connection == 0) {
        Assert_Fail(gGt2CallbackConnectionAssertText, gGt2CallbackFileName, 0, 0xba);
    }
    if (connection == 0) {
        return 1;
    }
    if (connection->callbacks.closed == 0) {
        return 1;
    }
    connection->useCount += 1;
    connection->socket->useCount += 1;
    connection->callbacks.closed(connection, reason);
    connection->useCount -= 1;
    connection->socket->useCount -= 1;
    if (connection->socket->isFreePending != 0 && connection->socket->useCount == 0) {
        Gt2_FreeSocket(connection->socket);
        return 0;
    }
    return 1;
}
