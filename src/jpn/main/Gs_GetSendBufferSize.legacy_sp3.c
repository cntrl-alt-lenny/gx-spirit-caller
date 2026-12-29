/* The numbers are those of BSD sockets. */
#include "../game/gs_sockets.h"

#define SOL_SOCKET 0xffff
#define SO_SNDBUF 0x1001

/* Asks for the size of the send buffer; see Gs_GetSocketOptionStub: the answer is always 0. */
int Gs_GetSendBufferSize(int socket) {
    int value;
    int size = sizeof(value);

    if (Gs_GetSocketOptionStub(socket, SOL_SOCKET, SO_SNDBUF, &value, &size) == -1) {
        return -1;
    }
    return value;
}
