#include "../game/socket_service.h"
#include "../game/cps_addresses.h"
#include "../game/socket_config.h"
#include "../game/dns_servers.h"

void SOCLi_SetMyIP(void) {
    SoclConfig *c = gSoclConfig;
    unsigned int fl = gSOCLi_DhcpState;

    gOwnIpAddress = c->address;
    gSubnetMask = c->subnetMask;
    gGatewayIpAddress = c->gateway;
    gDnsServers[0] = c->nameServers[0];
    gDnsServers[1] = c->nameServers[1];
    gSOCLi_DhcpState = fl | 2;
}
