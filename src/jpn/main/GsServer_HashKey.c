#include "../game/server_browser.h"

/* The hash function of a server's table of keys. */
int GsServer_HashKey(void *item, int bucketCount) {
    return Gs_HashStringIgnoreCase((signed char *)((GsServerKey *)item)->name, bucketCount);
}
