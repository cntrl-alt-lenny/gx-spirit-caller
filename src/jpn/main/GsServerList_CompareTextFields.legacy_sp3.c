#include <runtime/string_compare.h>

#include "../game/server_browser.h"

/* Sort callback: compares the texts of the sort key. */
int GsServerList_CompareTextFields(GsServer **a, GsServer **b) {
    int result;

    result = strcmp(
        (const unsigned char *)GsServer_GetStringField(*a, gGsServerListBeingSorted->sortKey,
                                                       gGsServerEmptyString),
        (const unsigned char *)GsServer_GetStringField(*b, gGsServerListBeingSorted->sortKey,
                                                       gGsServerEmptyString));
    if (gGsServerListBeingSorted->ascending == 0) {
        result = -result;
    }
    return result;
}
