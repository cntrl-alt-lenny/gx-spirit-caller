#include <nitro/os_time.h>
#include "../game/dwc_session.h"

extern char gWcmAnyBssid[];
extern char gWcmAnyNetworkName[];
extern void DwcAp_StartSearch(const void *bssid, const void *ssid, int channel, int options);

/* Starts the search for any network at the first channel. Returns state 3. */
int DwcAp_StartFirstSearch(DwcApWork *work) {
    work->tick = OS_GetTick();
    work->channel = 0;
    work->tick = OS_GetTick();
    DwcAp_StartSearch(gWcmAnyBssid, gWcmAnyNetworkName, work->channel, 0x200000);
    return 3;
}
