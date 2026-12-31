/* Sort callback: orders two objects by the number stored under the current sort key. */
#include "../game/server_browser.h"

int GsServerList_CompareNumericFields(GsServer **a, GsServer **b) {
    GsServer *right = *b;
    GsServer *left = *a;
    double l = GsServer_GetNumericField(left, gGsServerListBeingSorted->sortKey, 0.0);
    double r = GsServer_GetNumericField(right, gGsServerListBeingSorted->sortKey, 0.0);
    double diff = l - r;

    if (!gGsServerListBeingSorted->ascending) {
        diff = 0.0 - diff;
    }
    if ((float)diff > 0.0f) {
        return 1;
    }
    return (float)diff < 0.0f ? -1 : 0;
}
