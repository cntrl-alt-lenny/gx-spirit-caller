/* SOCL_InetAtoH: critsec — save-state + helper + restore-state. */

#include <nitro/os_irq.h>

typedef struct { int f0; int f4; } pair_0206e224_t;
extern pair_0206e224_t data_0219ee54;

extern int  CPS_Resolve(void *p);

int SOCL_InetAtoH(void *p) {
    int saved, s0, s4, r;
    saved = OS_DisableIrq();
    s0 = data_0219ee54.f0;
    s4 = data_0219ee54.f4;
    data_0219ee54.f0 = 0;
    data_0219ee54.f4 = 0;
    r = CPS_Resolve(p);
    data_0219ee54.f0 = s0;
    data_0219ee54.f4 = s4;
    OS_RestoreIrq(saved);
    return r;
}
