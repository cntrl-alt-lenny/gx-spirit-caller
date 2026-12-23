#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

extern char data_0219efd8[];
extern int data_0219ee30;

int CPS_CalmDown(void) {
    int saved = OS_DisableIrq();
    int result = OS_IsThreadTerminated(data_0219efd8);
    if (result == 0) {
        if (data_0219ee30 == 0) {
            data_0219ee30 = 1;
            OS_WakeupThreadDirect(data_0219efd8);
        }
    }
    OS_RestoreIrq(saved);
    return result;
}
