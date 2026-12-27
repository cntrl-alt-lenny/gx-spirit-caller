#include <nitro/os_sync.h>

extern int data_0219eef0;
extern void OS_Sleep(unsigned int delay);

void func_0207445c(void) {
    if (data_0219eef0 == 0) {
        OS_YieldThread();
    } else {
        OS_Sleep(data_0219eef0);
    }
}
