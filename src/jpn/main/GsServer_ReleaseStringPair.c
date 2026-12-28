#include "../game/server_browser.h"

/* Gives back both shared texts of an item of GsServer.keys. */
void GsServer_ReleaseStringPair(void *item) {
    GsServerKey *pair = item;

    GsServerList_ReleaseString(0, pair->name);
    GsServerList_ReleaseString(0, pair->value);
}
