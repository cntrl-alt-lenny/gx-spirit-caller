#include "../game/server_browser.h"

/* The server's port, its two bytes swapped. */
/* The port in host byte order. */
unsigned short GsServer_GetPort(GsServer *server) {
    unsigned short x = server->port;
    return (unsigned short)(((x >> 8) & 0xff) | ((x << 8) & 0xff00));
}
