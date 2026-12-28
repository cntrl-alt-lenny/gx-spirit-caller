#include <nitro/os_irq.h>

typedef struct {
    char           _pad[0x150];
    unsigned short h_150;
} state_021a8d2c_h150_t;

extern state_021a8d2c_h150_t *gWmSystemWork;

int WM_GetAID(void) {
    int saved = OS_DisableIrq();
    state_021a8d2c_h150_t *p = gWmSystemWork;
    int v = p ? p->h_150 : 0;
    OS_RestoreIrq(saved);
    return v;
}
