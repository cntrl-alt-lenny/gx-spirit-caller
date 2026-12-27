#include <nitro/os_sync.h>

extern int data_0219ee10;
extern void OS_Sleep(unsigned int delay);

void func_02074374(void) {
    if (data_0219ee10 == 0) {
        OS_YieldThread();
    } else {
        OS_Sleep(data_0219ee10);
    }
}
