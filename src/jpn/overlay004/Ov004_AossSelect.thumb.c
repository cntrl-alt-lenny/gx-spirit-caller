#pragma thumb on
#include "ov004_aoss.h"

extern int SOC_Poll(AossPoll *fds, unsigned int count, long long timeout);

/* select, for one readable socket: polls it for the time given in seconds and
 * microseconds. */
int Ov004_AossSelect(int count, AossPoll *read, AossPoll *write, AossPoll *except,
                     AossTimeval *timeout) {
    AossPoll poll;
    u64 ticks = 0;

    poll = *read;
    ticks += timeout->seconds * 0x01ff6210 / 64;
    ticks += timeout->microseconds * 0x01ff6210 / 64;
    return SOC_Poll(&poll, 1, ticks);
}
