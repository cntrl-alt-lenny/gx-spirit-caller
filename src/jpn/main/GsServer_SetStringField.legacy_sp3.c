#include "../game/server_browser.h"

void GsServer_SetStringField(GsServer *server, char *name, char *value) {
    GsServerKey pair;

    pair.name = GsServerList_InternString(0, name);
    pair.value = GsServerList_InternString(0, value);
    GsHash_SetItem(server->keys, &pair);
}
