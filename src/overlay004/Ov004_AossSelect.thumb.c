#pragma thumb on
#include "ov004_aoss.h"

struct PollFd;
extern int SOC_Poll(struct PollFd *fds, unsigned int count, long long timeout);

/* select, for one readable socket: polls it for the time given in seconds and
 * microseconds. */
int Ov004_AossSelect(int count, PollFd *read, PollFd *write, PollFd *except,
                     AossTimeval *timeout) {
    PollFd poll;
    u64 ticks = 0;

    poll = *read;
    ticks += timeout->seconds * 0x01ff6210 / 64;
    ticks += timeout->microseconds * 0x01ff6210 / 64;
    return SOC_Poll(&poll, 1, ticks);
}
