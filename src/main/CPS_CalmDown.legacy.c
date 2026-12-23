#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

extern char data_0219f0b8[];
extern int data_0219ef10;

int CPS_CalmDown(void) {
    int saved = OS_DisableIrq();
    int result = OS_IsThreadTerminated(data_0219f0b8);
    if (result == 0) {
        if (data_0219ef10 == 0) {
            data_0219ef10 = 1;
            OS_WakeupThreadDirect(data_0219f0b8);
        }
    }
    OS_RestoreIrq(saved);
    return result;
}
