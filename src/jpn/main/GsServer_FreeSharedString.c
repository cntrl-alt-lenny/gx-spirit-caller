#include "../game/server_browser.h"

void GsServer_FreeSharedString(void *item) {
    GsMem_Free(((GsSharedString *)item)->text);
}
