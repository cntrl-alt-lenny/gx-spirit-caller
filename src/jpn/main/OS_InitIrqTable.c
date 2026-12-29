#include "../game/irq_wait.h"
#include "../game/irq_control.h"

void OS_InitIrqTable(void) {
    OSi_IrqCheckBuf.tail = 0, OSi_IrqCheckBuf.head = 0;
}
