#pragma thumb on
#include "ov004_aoss.h"
/* select, for one readable socket: polls it for the time given in seconds and
 * microseconds. */
extern int func_0206e5a8(AossPoll *polls, int count, u64 ticks);
int func_ov004_021dbdf4(int count, AossPoll *read, AossPoll *write, AossPoll *except, AossTimeval *timeout) {
    AossPoll poll;
    u64 ticks = 0;
    poll = *read;
    ticks += timeout->seconds * 0x01ff6210 / 64;
    ticks += timeout->microseconds * 0x01ff6210 / 64;
    return func_0206e5a8(&poll, 1, ticks);
}
