#include "../game/gs_sockets.h"
#include "../game/nat_session.h"
#include "../game/gs_local_host.h"

unsigned int GsNat_ChooseLocalAddress(void) {
    int i;
    HostEntry *host;
    int result = 0;
    unsigned int *addr;
    host = Gs_GetLocalHost();
    if (host == 0) {
        return result;
    }
    for (i = 0; ; i++) {
        addr = host->addresses[i];
        if (addr == 0) {
            break;
        }
        if (*addr != 0x0100007f) {
            result = *addr;
            if (Gs_IsPrivateIpv4Address(addr) != 0) {
                return result;
            }
        }
    }
    return result;
}



