#include "../game/datagrams.h"

extern char gGt2CallbackFileName[];
extern char gGt2CallbackConnectionAssertText[];

int Gt2_NotifyConnectResult(Gt2Connection *connection, int result, void *message, int size) {
    if (connection == 0) {
        Assert_Fail(gGt2CallbackConnectionAssertText, gGt2CallbackFileName, 0, 0x69);
    }
    if (connection == 0) {
        return 1;
    }
    connection->connectResult = result;
    if (connection->callbacks.connected == 0) {
        return 1;
    }
    if (size == 0 || message == 0) {
        message = 0;
        size = 0;
    }
    connection->useCount += 1;
    connection->socket->useCount += 1;
    connection->callbacks.connected(connection, result, message, size);
    connection->useCount -= 1;
    connection->socket->useCount -= 1;
    if (connection->socket->isFreePending != 0 && connection->socket->useCount == 0) {
        Gt2_FreeSocket(connection->socket);
        return 0;
    }
    return 1;
}
