#include "../game/sockets.h"

struct Socket;
extern int SOCL_Connect(struct Socket *socket, unsigned short port, unsigned int address);

int SOC_Connect(int s, SocketAddress *sa) {
    unsigned int a = sa->address;

    return SOCL_Connect((Socket *)s, ((sa->port >> 8) & 0xff) | ((sa->port << 8) & 0xff00), ((a >> 24) &
        0xff) | ((a >> 8) & 0xff00) | ((a << 8) & 0xff0000) | ((a << 24) & 0xff000000));
}
