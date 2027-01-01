/* Sends data over a connected socket. */
#include "game/gs_sockets.h"

typedef struct Socket Socket;
extern int SOCL_WriteTo(Socket *s, char *data, int size, unsigned short port, int address,
        int flags);
int SOC_SendBuffer(int sock, const void *buf, int len, int flags) {
    return SOCL_WriteTo((Socket *)sock, (char *)buf, len, 0, 0, flags);
}
