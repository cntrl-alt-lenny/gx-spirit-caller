#include "../game/runtime_string.h"
#include "../game/server_browser.h"

/* Compares the names of two items of GsServer.keys. */
int GsServer_CompareKeys(void *a, void *b) {
    return Runtime_CompareIgnoringCase(((GsServerKey *)a)->name, ((GsServerKey *)b)->name);
}
