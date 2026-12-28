typedef struct {
    int f0;
    int f4;
    int f8;
    int fc;
    int f10;
    int f14;
} cfg_0206baec_t;

typedef struct {
    int a;
    int b;
} pair_0206baec_t;

extern cfg_0206baec_t *gSoclConfig;
extern unsigned int gSOCLi_DhcpState;
extern int gSubnetMask;
extern int gGatewayIpAddress;
extern int gOwnIpAddress;
extern pair_0206baec_t gDnsServers;

void SOCLi_SetMyIP(void) {
    cfg_0206baec_t *c = gSoclConfig;
    unsigned int fl = gSOCLi_DhcpState;

    gOwnIpAddress = c->f4;
    gSubnetMask = c->f8;
    gGatewayIpAddress = c->fc;
    gDnsServers.a = c->f10;
    gDnsServers.b = c->f14;
    gSOCLi_DhcpState = fl | 2;
}
