#include "../game/dns_servers.h"

extern unsigned int SOCL_GetHostID(void);

int SOCL_SetResolver(int a, int b) {
    if (SOCL_GetHostID() == 0) {
        return -0x27;
    }
    gDnsServers[0] = a;
    gDnsServers[1] = b;
    return 0;
}
