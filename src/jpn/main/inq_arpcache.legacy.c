/* The MAC address for an IP address: our own, the broadcast one, or from the cache (NULL when it
 * is not there). Finding an entry counts as a use of it. */
#include "../game/network_packets.h"
#include <nitro/os_irq.h>
#include <nitro/os_time.h>

#include "../game/cps.h"

extern u8 gCpsBroadcastMacAddress[];

void *inq_arpcache(int address) {
    enum { ENTRY_SIZE = sizeof(CpsArpEntry), TICK_OFFSET = ENTRY_SIZE - sizeof(u16) };
    unsigned int i;
    void *result;
    int previousMask;

    previousMask = OS_DisableIrq();
    result = 0;
    if (address == CPS_LOOPBACK_ADDRESS || address == gOwnIpAddress) {
        result = gOwnMacAddress;
    } else if (is_broadcast(address) != 0 || is_multicast(address) != 0) {
        result = gCpsBroadcastMacAddress;
    } else {
        for (i = 0; i < CPS_ARP_ENTRY_COUNT; i++) {
            if (gArpCache[i].address == address) {
                long long now = OS_GetTick();

                /* The literal points at the first tick. */
                *(u16 *)((u8 *)&gArpCache + TICK_OFFSET + i * ENTRY_SIZE) = (u16)(now >> 16);
                result = gArpCache[i].mac;
                break;
            }
        }
    }
    OS_RestoreIrq(previousMask);
    return result;
}
