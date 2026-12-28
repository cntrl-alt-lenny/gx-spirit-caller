#include "../game/server_browser.h"

/* The port as it is kept; GsServer_GetPort swaps its bytes. */
unsigned short GsServer_GetNetworkPort(GsServer *server) {
    return server->port;
}
