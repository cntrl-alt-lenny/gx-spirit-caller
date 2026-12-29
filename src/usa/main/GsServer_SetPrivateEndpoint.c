/* Store the private address and port. */

#include "../game/server_browser.h"

void GsServer_SetPrivateEndpoint(GsServer *server, int privateAddress, unsigned short privatePort) {
    server->privateAddress = privateAddress;
    server->privatePort = privatePort;
}
