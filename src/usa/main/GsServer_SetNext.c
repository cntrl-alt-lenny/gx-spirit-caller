#include "../game/server_browser.h"

void GsServer_SetNext(GsServer *server, GsServer *next) {
    server->next = next;
}
