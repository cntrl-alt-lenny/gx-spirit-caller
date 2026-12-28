#include "game/socket_address.h" /* A socket number is the address of its object. */
struct Socket;
extern int SOCLi_ReadFrom(struct Socket *socket, int buffer, int size, unsigned short *port,
        unsigned int *addr,
    int flags);

/* Read the stacked output pointer only after the socket read succeeds. */
int SOC_RecvFrom(int sock, void *buf, int size, int flags, SocketAddress *volatile from) {
    unsigned short port;
    unsigned int addr;
    int ret;
    SocketAddress *dst;

    ret = SOCLi_ReadFrom((struct Socket *)sock,(int)buf, size, &port, &addr, flags);
    if (ret < 0) {
        return ret;
    }
    dst = from;
    if (dst == 0) {
        return ret;
    }
    dst->port = ((port >> 8) & 0xff) | ((port << 8) & 0xff00);
    dst->address = ((addr >> 24) & 0xff) | ((addr >> 8) & 0xff00) | ((addr << 8) & 0xff0000) |
        ((addr << 24) & 0xff000000);
    return ret;
}
