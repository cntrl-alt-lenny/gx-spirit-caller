/* Puts a MAC address into the ARP cache. An entry for the address is refreshed; a new one is made
 * only when `create` is set, in a free slot or else over the oldest. */
#include <nitro/os_time.h>

#include "../game/cps.h"

extern u8 gArpCache_Tick[]; /* gArpCache[0].tick */
extern int ip_islocal(unsigned int ip);

void reg_arprequest(u8 *mac, u32 address, int create) {
    u16 tick;
    unsigned int i;
    unsigned int chosen;
    u16 oldest;
    int age;

    if (address == CPS_LOOPBACK_ADDRESS) {
        return;
    }
    if (address == gOwnIpAddress) {
        return;
    }
    if (ip_islocal(address) == 0) {
        return;
    }
    if (is_multicast(address) != 0) {
        return;
    }
    tick = (u16)(OS_GetTick() >> 16);
    for (i = 0; i < CPS_ARP_ENTRY_COUNT; i++) {
        if (gArpCache[i].address == address) {
            *(u16 *)(gArpCache_Tick + i * sizeof(CpsArpEntry)) = tick;
            MI_CpuCopyBytes(mac, gArpCache[i].mac, CPS_MAC_SIZE);
            return;
        }
    }
    if (create == 0) {
        return;
    }
    oldest = 0;
    chosen = 0;
    for (i = 0; i < CPS_ARP_ENTRY_COUNT; i++) {
        if (gArpCache[i].address == 0) {
            chosen = i;
            break;
        }
        age = tick - gArpCache[i].tick;
        if ((s16)age > oldest) {
            chosen = i;
            oldest = age;
        }
    }
    gArpCache[chosen].address = address;
    MI_CpuCopyBytes(mac, gArpCache[chosen].mac, CPS_MAC_SIZE);
    *(u16 *)(gArpCache_Tick + chosen * sizeof(CpsArpEntry)) = tick;
}
