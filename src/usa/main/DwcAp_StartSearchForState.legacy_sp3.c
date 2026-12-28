#include <nitro/os_time.h>
#include "../game/dwc_session.h"

extern void *DwcAp_GetWorkBlock(int block);
extern void DwcAp_StartSearch(const void *bssid, const void *ssid, int channel, int options);
extern char gWcmAnyBssid[];
extern char gWcmAnyNetworkName[];

/* Starts the search that goes with a state: 3 for any network, 4 for found network number
 * candidate, 5 for the candidate's name. */
void DwcAp_StartSearchForState(int state) {
    DwcApWork *work = DwcAp_GetWorkBlock(0x10);

    /* The tick is stored as two words and each case keeps its own locals: other forms let the
     * compiler merge the cases. */
    switch (state) {
    case 3: {
        long long tick = OS_GetTick();
        signed char channel;
        ((int *)&work->tick)[0] = (int)tick;
        ((int *)&work->tick)[1] = (int)(tick >> 32);
        channel = work->channel;
        DwcAp_StartSearch(gWcmAnyBssid, gWcmAnyNetworkName, channel, 0x200000);
        break;
    }
    case 4: {
        long long tick = OS_GetTick();
        unsigned char index;
        unsigned short channel;
        ((int *)&work->tick)[0] = (int)tick;
        ((int *)&work->tick)[1] = (int)(tick >> 32);
        index = work->candidate;
        channel = work->found[index].channel;
        DwcAp_StartSearch(work->found[index].bssid, work->found[index].ssid, channel - 1,
                          0x300000);
        break;
    }
    case 5: {
        long long tick = OS_GetTick();
        unsigned char index;
        signed char channel;
        ((int *)&work->tick)[0] = (int)tick;
        ((int *)&work->tick)[1] = (int)(tick >> 32);
        index = work->candidate;
        channel = work->channel;
        DwcAp_StartSearch(gWcmAnyBssid, work->candidates[index].ssid, channel, 0x300000);
        break;
    }
    }
}
