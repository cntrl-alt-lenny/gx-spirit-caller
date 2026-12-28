#include <nitro/os_time.h>
#include "../game/dwc_session.h"

extern unsigned int SOC_GetHostID(void);
extern void DwcAp_ApplyDnsServers(DwcApWork *work);
extern unsigned long long _ll_udiv(unsigned long long a, unsigned long long b);

/* State 12: waits for an address of our own. Returns 13 to check the connection (15, no check,
 * when unkB is 1), 12 while waiting, and 11 after 10 seconds, marking the found network. */
int DwcAp_WaitForHostAddress(DwcApWork *work) {
    if (SOC_GetHostID()) {
        DwcAp_ApplyDnsServers(work);
        return (work->unkB == 1) ? 15 : 13;
    } else {
        unsigned long long elapsed = OS_GetTick() - work->tick;
        /* 33514000: ticks of 64 cycles to seconds */
        unsigned long long seconds = _ll_udiv(elapsed << 6, 33514000);
        if (seconds < 10) {
            return 12;
        }
        work->foundState[work->joinIndex].result = 1;
        return 11;
    }
}
