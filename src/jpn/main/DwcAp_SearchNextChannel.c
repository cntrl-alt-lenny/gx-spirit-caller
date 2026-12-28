#include <nitro/os_time.h>
#include "../game/dwc_session.h"

extern unsigned long long _ll_udiv(unsigned long long a, unsigned long long b);
extern int DwcAp_AdvanceSearch(DwcApWork *work, int state);
extern void DwcAp_StartSearch(const void *bssid, const void *ssid, int channel, int options);
extern char gWcmAnyBssid[];        /* the BSSID and */
extern char gWcmAnyNetworkName[];        /* the name of a search for any network (guess) */

/* State 3: after 300 ms on a channel, goes two channels on; past the last one, DwcAp_AdvanceSearch
 * says what comes next. Returns that, or 3. */
int DwcAp_SearchNextChannel(DwcApWork *work) {
    if (_ll_udiv((OS_GetTick() - work->tick) << 6, 33514) < 300) {
        goto again;
    }
    /* volatile: the original reads the channel back after the store */
    *(volatile signed char *)&work->channel = *(volatile signed char *)&work->channel + 2;
    if (*(volatile signed char *)&work->channel >= 13) {
        return DwcAp_AdvanceSearch(work, 3);
    }
    work->tick = OS_GetTick();
    DwcAp_StartSearch(gWcmAnyBssid, gWcmAnyNetworkName,
                      *(volatile signed char *)&work->channel, 0x200000);
again:
    return 3;
}
