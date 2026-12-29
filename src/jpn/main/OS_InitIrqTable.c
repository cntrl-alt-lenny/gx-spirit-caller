#include "../game/irq_control.h"

typedef struct {
    int f_0;
    int f_4;
} osi_irq_check_buf_t;

extern osi_irq_check_buf_t OSi_IrqCheckBuf;

void OS_InitIrqTable(void) {
    OSi_IrqCheckBuf.f_4 = 0, OSi_IrqCheckBuf.f_0 = 0;
}
