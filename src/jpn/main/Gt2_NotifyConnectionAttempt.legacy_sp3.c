#include "../game/datagrams.h"

extern char gGt2SocketConnectionAssertText[];
extern char gGt2CallbackFileName[];

/* Tells the game that a console wants to connect. Returns 0 if the socket was freed. */
int Gt2_NotifyConnectionAttempt(Gt2Socket *socket, Gt2Connection *connection, int address, int port,
                                int latency, void *message, int size) {
    if (socket == 0 || connection == 0) {
        Assert_Fail(gGt2SocketConnectionAssertText, gGt2CallbackFileName, 0, 0x3d);
    }
    if (socket == 0 || connection == 0) {
        return 1;
    }
    if (socket->connectAttempt == 0) {
        return 1;
    }
    if (size == 0 || message == 0) {
        message = 0;
        size = 0;
    }
    socket->useCount += 1;
    connection->useCount += 1;
    socket->connectAttempt(socket, connection, address, port, latency, message, size);
    socket->useCount -= 1;
    connection->useCount -= 1;
    if (socket->isFreePending != 0 && socket->useCount == 0) {
        Gt2_FreeSocket(socket);
        return 0;
    }
    return 1;
}
