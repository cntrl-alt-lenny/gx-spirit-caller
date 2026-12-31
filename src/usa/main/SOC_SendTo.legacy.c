#include "../game/gs_sockets.h"
#include "../game/sockets.h" /* A socket number is the address of its object. */
typedef struct Socket Socket;
extern int SOCL_WriteTo(Socket *s, char *data, int size, unsigned short port, int address,
        int flags);

static inline unsigned short Swap16_0206ec58(unsigned short v) {
    return ((v >> 8) & 0xff) | ((v << 8) & 0xff00);
}

static inline unsigned int Swap32_0206ec58(unsigned int v) {
    return ((v >> 24) & 0xff) | ((v >> 8) & 0xff00) | ((v << 8) & 0xff0000) | ((v << 24) &
        0xff000000);
}

int SOC_SendTo(int sock, const void *buf, int len, int flags, SocketAddress *to) {
    unsigned short port;
    unsigned int addr;

    if (to) {
        port = Swap16_0206ec58(to->port);
        addr = Swap32_0206ec58(to->address);
    } else {
        port = 0;
        addr = 0;
    }
    return SOCL_WriteTo((Socket *)sock, (char *)buf, len, port, addr, flags);
}
