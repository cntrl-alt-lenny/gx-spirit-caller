#include "../game/gt2_data.h"
#include "../game/datagrams.h"

/* Shows the game a datagram that was sent or has arrived. Returns 0 if the socket was freed. */
int Gt2_NotifyPacket(Gt2Socket *socket, Gt2Connection *connection, int address, int port,
                     int isReset, void *data, int size, int isSent) {
    Gt2DatagramCallback callback;

    if (socket == 0) {
        Assert_Fail(gGt2SocketAssertText, gGt2CallbackFileName, 0, 0x160);
    }
    if (socket == 0) {
        return 1;
    }
    callback = isSent ? socket->sentDatagram : socket->receivedDatagram;
    if (callback == 0) {
        return 1;
    }
    if (size == 0 || data == 0) {
        data = 0;
        size = 0;
    }
    socket->useCount++;
    if (connection) {
        connection->useCount++;
    }
    callback(socket, connection, address, port, isReset, data, size);
    socket->useCount--;
    if (connection) {
        connection->useCount--;
    }
    if (socket->isFreePending && socket->useCount == 0) {
        Gt2_FreeSocket(socket);
        return 0;
    }
    return 1;
}
