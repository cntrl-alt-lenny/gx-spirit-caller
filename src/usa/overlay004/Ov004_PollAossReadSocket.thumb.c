#pragma thumb on
#include "../game/gs_sockets.h"
#include "ov004_aoss.h"

struct PollFd;

/* Polls one socket. It scales both timeout fields by the same factor. */
int Ov004_PollAossReadSocket(int count, PollFd *read, PollFd *write, PollFd *except,
                     AossTimeval *timeout) {
    PollFd poll;
    u64 ticks = 0;

    poll = *read;
    ticks += timeout->seconds * 0x01ff6210 / 64;
    ticks += timeout->microseconds * 0x01ff6210 / 64;
    return SOC_Poll(&poll, 1, ticks);
}
