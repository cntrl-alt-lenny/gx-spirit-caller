#include "../game/datagrams.h"

/* Sends to an address in network byte order and a port in host byte order. */
int GsNat_SendDatagram(int socket, unsigned int address, int port, void *data, int size) {
    SocketAddress to;

    to.address = address;
    to.family = ADDRESS_FAMILY_IPV4;
    to.port = SWAP_BYTES_16(port);
    return Gs_SendDatagram(socket, data, size, 0, &to, 8);
}
