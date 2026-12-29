#include "../game/server_browser.h"

/* The port in host byte order. */
unsigned short GsServer_GetPort(GsServer *server) {
    unsigned short x = server->port;
    return (unsigned short)(((x >> 8) & 0xff) | ((x << 8) & 0xff00));
}
