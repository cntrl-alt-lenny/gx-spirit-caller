#include "../game/server_browser.h"

/* Frees a server with its keys. The caller's pointer is not cleared. */
void GsServer_FreeRecord(GsServer **item) {
    GsServer *server = *item;

    GsHash_FreeTable(server->keys);
    server->keys = 0;
    GsMem_Free(server);
}
