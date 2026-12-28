#include "../game/datagrams.h"

extern char gGt2SocketAssertText[];
extern char gGt2CallbackFileName[];

/* Offers the game a datagram from an address without a connection. Returns 0 if the socket was
 * freed. */
int Gt2_HandleUnknownSender(Gt2Socket *socket, int address, int port, void *data, int size,
                            int *isForGame) {
    *isForGame = 0;
    if (socket == 0) {
        Assert_Fail(gGt2SocketAssertText, gGt2CallbackFileName, 0, 0x197);
    }
    if (socket == 0) {
        return 1;
    }
    if (socket->unknownPeer == 0) {
        return 1;
    }
    if (size == 0 || data == 0) {
        data = 0;
        size = 0;
    }
    socket->useCount += 1;
    *isForGame = socket->unknownPeer(socket, address, port, data, size);
    socket->useCount -= 1;
    if (socket->isFreePending != 0 && socket->useCount == 0) {
        Gt2_FreeSocket(socket);
        return 0;
    }
    return 1;
}
