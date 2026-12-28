#include <nitro/os_irq.h>

typedef struct {
    int f0;
    int f4;
} pair_0206e224_t;

extern pair_0206e224_t gDnsServers;
extern unsigned int CPS_Resolve(char *str);

int SOCL_InetAtoH(void *p) {
    int saved, s0, s4, r;

    saved = OS_DisableIrq();
    s0 = gDnsServers.f0;
    s4 = gDnsServers.f4;
    gDnsServers.f0 = 0;
    gDnsServers.f4 = 0;
    r = CPS_Resolve(p);
    gDnsServers.f0 = s0;
    gDnsServers.f4 = s4;
    OS_RestoreIrq(saved);
    return r;
}
