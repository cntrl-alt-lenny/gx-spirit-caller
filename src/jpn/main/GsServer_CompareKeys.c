#include "../game/server_browser.h"

extern int Runtime_CompareIgnoringCase(const char *a, const char *b);

/* Compares the names of two items of GsServer.keys. */
int GsServer_CompareKeys(void *a, void *b) {
    return Runtime_CompareIgnoringCase(((GsServerKey *)a)->name, ((GsServerKey *)b)->name);
}
