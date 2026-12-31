#include "../game/dwc_session.h"
#include "../game/dwc_ap.h"
#include "../game/network_tables.h"
#include <runtime/string_compare.h>

int DwcAp_ClassifyFreeSpot(DwcApFound *rec) {
    DwcApWork *g = DwcAp_GetWorkBlock(0x10);

    if (g->networkFilter == 0 || g->networkFilter == 6) {
        if (strncmp(rec->ssid, gDwcApFreeSpotName, 8) == 0) {
            return 8;
        }
    }
    return 0;
}
