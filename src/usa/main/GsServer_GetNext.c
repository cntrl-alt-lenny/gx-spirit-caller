#include "../game/server_browser.h"

GsServer *GsServer_GetNext(GsServer *server) {
    return server->next;
}
