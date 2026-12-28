#include <nitro/os_time.h>
#include "../game/dwc_session.h"

extern unsigned long long _ll_udiv(unsigned long long, unsigned long long);
extern int DwcAp_AdvanceSearch(DwcApWork *work, int state);
extern void DwcAp_StartSearch(const void *bssid, const void *ssid, int channel, int options);

/* State 4: searches again for one found network after the other. Goes on to the next when this one
 * is done or 150 ms have passed. Returns the next state. */
int DwcAp_RunFoundApSearch(DwcApWork *work) {
    if (_ll_udiv((OS_GetTick() - work->tick) << 6, 33514) >= 150 ||
        work->foundState[work->candidate].isDone == 1) {
        work->foundState[work->candidate].isDone = 1;
        while (work->candidate < work->foundCount) {
            if (!work->foundState[work->candidate].isDone) {
                break;
            }
            work->candidate++;
        }
        if (work->foundCount <= work->candidate) {
            work->candidate = 0;
            return DwcAp_AdvanceSearch(work, 4);
        }
        work->tick = OS_GetTick();
        DwcAp_StartSearch(work->found[work->candidate].bssid, work->found[work->candidate].ssid,
                          work->found[work->candidate].channel - 1, 0x300000);
    }
    return 4;
}
