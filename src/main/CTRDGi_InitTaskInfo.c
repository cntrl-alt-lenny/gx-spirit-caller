/* CTRDGi_InitTaskInfo: clears the 0x24 bytes at a. */
#include <nitro/mi.h>

void CTRDGi_InitTaskInfo(void *task) {
    MI_CpuFill8(task, 0, 0x24);
}
