#pragma thumb on
#include "ov004_aoss.h"

/* An address of the same network: the next one up, or number 1 when that would
 * be the broadcast address. */
u32 Ov004_GetNextAossAddress(u32 address, u32 netmask) {
    u32 network = address & netmask;
    u32 hosts = ~netmask;
    u32 host = address & ~netmask;
    u32 next = network | (host + 1);
    u32 broadcast = network | hosts;

    if (next < broadcast) {
        return next;
    }
    return network | 1;
}
