#include "../game/gs_sockets.h"
#include "../game/peer_socket.h"
#include "../game/datagrams.h"

extern int Gs_IsSocketReadable(int a0);
extern int Gs_ReceiveDatagram(int sock, void *buffer, int size, int flags, SocketAddress *from,
                              int *fromLen);

/* Handles all datagrams that have arrived. */
int Gt2_ReceiveDatagrams(Gt2Socket *socket) {
    unsigned char data[0x5dc];
    SocketAddress from;
    int fromLength;
    int size;
    int error;

    while (Gs_IsSocketReadable(socket->handle)) {
        fromLength = sizeof(from);
        size = Gs_ReceiveDatagram(socket->handle, data, sizeof(data), 0, &from,
                                  &fromLength);
        if (size == -1) {
            error = Gs_GetSocketError(socket->handle);
            if (error == -15) {
                if (!Gt2_HandleSocketErrorMinus15(socket, from.address,
                                                  SWAP_BYTES_16(from.port))) {
                    return 0;
                }
            } else if (error != -35) {
                Gt2_HandleSocketFailure(socket);
                return 0;
            }
        } else {
            if (!Gt2_DispatchDatagram(socket, data, size, from.address,
                                      SWAP_BYTES_16(from.port))) {
                return 0;
            }
        }
    }
    return 1;
}
