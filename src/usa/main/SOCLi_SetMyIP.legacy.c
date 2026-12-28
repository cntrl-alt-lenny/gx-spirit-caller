#include "../game/dns_servers.h"

typedef struct {
    int f0;
    int f4;
    int f8;
    int fc;
    int f10;
    int f14;
} cfg_0206baec_t;

extern cfg_0206baec_t *gSoclConfig;
extern unsigned int gSOCLi_DhcpState;
extern int gSubnetMask;
extern int gGatewayIpAddress;
extern int gOwnIpAddress;

void SOCLi_SetMyIP(void) {
    cfg_0206baec_t *c = gSoclConfig;
    unsigned int fl = gSOCLi_DhcpState;

    gOwnIpAddress = c->f4;
    gSubnetMask = c->f8;
    gGatewayIpAddress = c->fc;
    gDnsServers[0] = c->f10;
    gDnsServers[1] = c->f14;
    gSOCLi_DhcpState = fl | 2;
}
