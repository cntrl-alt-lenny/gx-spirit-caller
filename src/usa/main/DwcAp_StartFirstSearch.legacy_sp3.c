#include "../game/dwc_ap_scan.h"
#include "../game/network_tables.h"
#include <nitro/os_time.h>
#include "../game/dwc_session.h"

/* Starts the search for any network at the first channel. Returns state 3. */
int DwcAp_StartFirstSearch(DwcApWork *work) {
    work->tick = OS_GetTick();
    work->channel = 0;
    work->tick = OS_GetTick();
    DwcAp_StartSearch(gWcmAnyBssid, gWcmAnyNetworkName, work->channel, 0x200000);
    return 3;
}
