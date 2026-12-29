#include "../game/task_node.h"
#include <nitro/mi.h>
#include <nitro/os_irq.h>

void Task_ClearMemory(void *self, int n) {
    int saved = OS_DisableIrq();
    MI_CpuFill8(self, 0, n);
    OS_RestoreIrq(saved);
}
