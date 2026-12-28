#include "../game/server_browser.h"

extern char gGsServerPtrAssertText[];    /* "server" */
extern char gGsServerFileName[];    /* "sb_server.c" */

/* The value of a key, or `fallback` if the server has no such key. A null server is an
 * assertion failure. */
const char *GsServer_GetStringField(GsServer *server, const char *name, const char *fallback) {
    GsServerKey *found;
    GsServerKey key;

    if (server == 0) {
        Assert_Fail(gGsServerPtrAssertText, gGsServerFileName, 0, 0x97);
    }
    if (server == 0) {
        return 0;
    }

    key.name = (char *)name;
    found = GsHash_FindItem(server->keys, &key);
    if (found != 0) {
        fallback = found->value;
    }
    return fallback;
}
