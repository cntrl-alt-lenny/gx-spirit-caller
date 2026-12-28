#include "../game/server_browser.h"

/* The hash function of the table of shared texts. */
int GsServer_HashSharedString(void *item, int bucketCount) {
    return Gs_HashStringIgnoreCase((signed char *)((GsSharedString *)item)->text, bucketCount);
}
