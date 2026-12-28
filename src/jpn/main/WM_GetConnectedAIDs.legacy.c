#include <nitro/os_irq.h>

typedef struct {
    char _pad[0x14c];
    int  f_14c;
} state_021a8d2c_inner_t;

extern state_021a8d2c_inner_t *gWmSystemWork;

unsigned short WM_GetConnectedAIDs(void) {
    int saved = OS_DisableIrq();
    int v = gWmSystemWork ? gWmSystemWork->f_14c : 0;
    OS_RestoreIrq(saved);
    return (unsigned short)v;
}
