#include "../game/gs_service_data.h"
#include "../game/server_browser.h"

/* Gives one use of a shared text back; the last one deletes it. */
void GsServerList_ReleaseString(GsServerList *list, char *text) {
    char *key[3]; /* only [0], as GsSharedString.text; the original has this much room */
    GsSharedString *shared;

    key[0] = text;
    shared = GsHash_FindItem(GsServer_GetStringTable(list), key);

    if (shared == 0) {
        Assert_Fail(gGsServerListValAssertText, gGsServerListFileName, 0, 0xf4);
    }
    if (shared == 0) {
        return;
    }

    *(volatile int *)&shared->refCount -= 1;
    if (*(volatile int *)&shared->refCount != 0) {
        return;
    }

    GsHash_DeleteItem(GsServer_GetStringTable(list), key);
}
