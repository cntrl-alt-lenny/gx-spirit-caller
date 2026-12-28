/* The MAC address for an IP address: our own, the broadcast one, or from the cache (NULL when it
 * is not there). Finding an entry counts as a use of it. */
#include <nitro/os_irq.h>
#include <nitro/os_time.h>

#include "../game/cps.h"

extern int is_broadcast(int address);
extern u8 gCpsBroadcastMacAddress[];
extern u8 gArpCache_Tick[]; /* &gArpCache[0].tick */

void *inq_arpcache(int address) {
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

                /* gArpCache[i].tick through its own symbol, 0xc an entry, as in the original. */
                *(unsigned short *)(gArpCache_Tick + i * 0xc) = (unsigned short)(now >> 16);
                result = gArpCache[i].mac;
                break;
            }
        }
    }
    OS_RestoreIrq(previousMask);
    return result;
}
