/* The assembly IRQ primitive returns its previous mask in r0. */
#include <nitro/os_cache.h>
#include <nitro/os_irq.h>

typedef struct {
    char _pad[0x86];
    unsigned short h_86;
} state_inner_t;

typedef struct {
    int f_0;
    state_inner_t *p;
} state_t;

extern state_t *data_021a8c4c;

int WMi_GetMPReadyAIDs(void) {
    state_inner_t *p;
    unsigned short value;
    int saved;
    saved = OS_DisableIrq();
    if (data_021a8c4c) {
        p = data_021a8c4c->p;
        DC_InvalidateRange(&p->h_86, 2);
        value = p->h_86;
    } else {
        value = 0;
    }
    OS_RestoreIrq(saved);
    return value;
}

