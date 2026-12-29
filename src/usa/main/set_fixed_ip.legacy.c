#include "../game/sockets.h"
#include "../game/thread_ops.h"
#include "../game/cps_addresses.h"
#include "../game/socket_callbacks.h"
/* set_fixed_ip: poll loop; waits up to 0x17 ticks (48-bit timer >> 16)
 * while the callback at gCpsLinkIsOnFunc stays non-zero. */
#include <nitro/os_time.h>

extern unsigned char gCpsIpConflict;
extern void send_arprequest(unsigned int ip);
extern void reset_network_vars(int networkState);

void set_fixed_ip(void) {
    unsigned int t0;

    gCpsNotify();
    if (gOwnIpAddress == 0) {
        return;
    }
    send_arprequest(gOwnIpAddress);
    OS_Sleep(100);
    send_arprequest(gOwnIpAddress);
    t0 = (unsigned int)(OS_GetTick() >> 16);
    while (gCpsLinkIsOnFunc() != 0 && (int)((unsigned int)(OS_GetTick() >> 16) - t0) < 0x17) {
        if (gCpsIpConflict != 0) {
            reset_network_vars(4);
            return;
        }
        OS_Sleep(100);
    }
}
