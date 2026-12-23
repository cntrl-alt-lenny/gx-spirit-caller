/* WM_GetConnectedAIDs: IRQ-bracketed null-checked load with u16 zero-extend.
 * Return `data->p ? (uint16_t)data->p->f_14c : 0`.
 */

#include <nitro/os_irq.h>

typedef struct {
    char _pad[0x14c];
    int  f_14c;
} state_021a8d2c_inner_t;

extern state_021a8d2c_inner_t *data_021a8c4c;

unsigned short WM_GetConnectedAIDs(void) {
    int saved = OS_DisableIrq();
    int v = data_021a8c4c ? data_021a8c4c->f_14c : 0;
    OS_RestoreIrq(saved);
    return (unsigned short)v;
}
