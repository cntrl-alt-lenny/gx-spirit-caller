#include "../game/server_browser.h"

extern int Runtime_CompareIgnoringCase(const char *a, const char *b);

/* Sort callback: compares the texts of the sort key, ignoring case. */
int GsServerList_CompareTextKeys(GsServer **a, GsServer **b) {
    int result;

    result = Runtime_CompareIgnoringCase(
        GsServer_GetStringField(*a, gGsServerListBeingSorted->sortKey, gGsServerEmptyString),
        GsServer_GetStringField(*b, gGsServerListBeingSorted->sortKey, gGsServerEmptyString));
    if (gGsServerListBeingSorted->ascending == 0) {
        result = -result;
    }
    return result;
}
