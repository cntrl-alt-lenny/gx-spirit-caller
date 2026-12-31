#include "../game/server_browser.h"

int GsServerList_CompareIntFields(void *a, void *b) {
    int result;
    a = *(void **)a;
    void *second = *(void **)b;
    result = GsServer_GetIntField(a, (unsigned char *)gGsServerListBeingSorted->sortKey, 0);
    result -= GsServer_GetIntField(second, (unsigned char *)gGsServerListBeingSorted->sortKey, 0);
    if (gGsServerListBeingSorted->ascending == 0) {
        result = -result;
    }
    return result;
}

