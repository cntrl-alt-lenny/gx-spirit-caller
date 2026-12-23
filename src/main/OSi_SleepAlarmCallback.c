#include <nitro/os_sync.h>

void OSi_SleepAlarmCallback(void **obj) {
    void *p = obj[0];
    obj[0] = 0;
    *(int *)((char *)p + 0xb0) = 0;
    OS_WakeupThreadDirect(p);
}
