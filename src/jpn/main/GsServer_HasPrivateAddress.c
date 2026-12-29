#include "../game/server_browser.h"

int GsServer_HasPrivateAddress(GsServer *server) {
    return (server->listFlags & 2) == 2;
}
