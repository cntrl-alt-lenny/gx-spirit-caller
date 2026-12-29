#include "../game/socket_service.h"
#include "../game/dns_servers.h"

int SOCL_SetResolver(int a, int b) {
    if (SOCL_GetHostID() == 0) {
        return -0x27;
    }
    gDnsServers[0] = a;
    gDnsServers[1] = b;
    return 0;
}
