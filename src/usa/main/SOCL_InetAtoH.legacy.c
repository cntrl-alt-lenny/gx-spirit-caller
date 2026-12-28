#include "../game/dns_servers.h"

#include <nitro/os_irq.h>

extern unsigned int CPS_Resolve(char *str);

int SOCL_InetAtoH(void *p) {
    int saved, s0, s4, r;

    saved = OS_DisableIrq();
    s0 = gDnsServers[0];
    s4 = gDnsServers[1];
    gDnsServers[0] = 0;
    gDnsServers[1] = 0;
    r = CPS_Resolve(p);
    gDnsServers[0] = s0;
    gDnsServers[1] = s4;
    OS_RestoreIrq(saved);
    return r;
}
