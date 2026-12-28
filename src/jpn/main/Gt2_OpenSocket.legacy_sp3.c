#include "../game/datagrams.h"

/* Opens a socket for connections: see Gt2_CreateBoundSocket. */
int Gt2_OpenSocket(Gt2Socket **socket, char *endpoint, int sendBufferSize, int receiveBufferSize,
                   Gt2SocketErrorCallback failed) {
    return Gt2_CreateBoundSocket(socket, endpoint, sendBufferSize, receiveBufferSize, failed);
}
