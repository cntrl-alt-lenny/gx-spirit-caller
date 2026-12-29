/* The numbers are those of BSD sockets. */
#include "../game/gs_sockets.h"

#define SOL_SOCKET 0xffff
#define SO_RCVBUF 0x1002

/* Asks for the size of the receive buffer; see Gs_GetSocketOptionStub: the answer is always 0. */
int Gs_GetReceiveBufferSize(int socket) {
    int value;
    int size = sizeof(value);

    if (Gs_GetSocketOptionStub(socket, SOL_SOCKET, SO_RCVBUF, &value, &size) == -1) {
        return -1;
    }
    return value;
}
