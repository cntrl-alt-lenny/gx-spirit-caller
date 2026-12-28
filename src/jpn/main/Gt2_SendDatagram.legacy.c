#include "../game/datagrams.h"

extern int Gs_GetSocketError(int unused0);
extern int Gs_IsSocketWritable(int a0);

/* Sends one datagram. Returns 1 also when it was not sent but the socket is still in use. */
int Gt2_SendDatagram(Gt2Socket *socket, int address, unsigned short port, char *data, int size) {
    int error;

    Gt2_NormalisePayload(&data, &size);
    if (Gs_IsSocketWritable(socket->handle) == 0) {
        return 1;
    }
    {
        SocketAddress to = {0};

        to.family = ADDRESS_FAMILY_IPV4;
        to.port = SWAP_BYTES_16(port);
        to.address = address;
        if (Gs_SendDatagram(socket->handle, data, size, 0, &to, sizeof(to)) == -1) {
            error = Gs_GetSocketError(socket->handle);
            if (error == -15) {
                if (Gt2_HandleSocketErrorMinus15(socket, address, port) == 0) {
                    return 0;
                }
            } else if (error == -42 || error == -6) {
                return 1;
            } else if (error != -35) {
                Gt2_HandleSocketFailure(socket);
                return 0;
            }
        } else if (socket->sentDatagram != 0) {
            if (Gt2_NotifyPacket(socket, Gt2_FindConnection(socket, address, port), address, port,
                                 0, data, size, 1)
                == 0) {
                return 0;
            }
        }
        return 1;
    }
}
