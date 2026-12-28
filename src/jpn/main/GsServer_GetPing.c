#include "../game/server_browser.h"

int GsServer_GetPing(GsServer *server) {
    return server->ping;
}
