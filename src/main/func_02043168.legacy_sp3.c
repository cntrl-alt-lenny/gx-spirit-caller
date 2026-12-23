#include <nitro/os_sync.h>

extern char *data_0219d9f0;
extern void func_020421d8(void *arg);

void func_02043168(void) {
    if (*(int *)(data_0219d9f0 + 0x1188) != 0) {
        if (OS_IsThreadTerminated(data_0219d9f0 + 0x111c) == 0) {
            return;
        }
    }
    OS_CreateThread(data_0219d9f0 + 0x111c, func_020421d8, data_0219d9f0, data_0219d9f0 + 0x1000, 0x1000, 0x10);
    OS_WakeupThreadDirect(data_0219d9f0 + 0x111c);
}
