#include <nitro/os_sync.h>

extern char *data_0219d910;
extern void DwcNetCheck_RunWorker(void);

void DwcNetCheck_StartWorker(void) {
    if (*(int *)(data_0219d910 + 0x1188) != 0) {
        if (OS_IsThreadTerminated(data_0219d910 + 0x111c) == 0) {
            return;
        }
    }
    OS_CreateThread(data_0219d910 + 0x111c, DwcNetCheck_RunWorker, data_0219d910, data_0219d910 + 0x1000, 0x1000, 0x10);
    OS_WakeupThreadDirect(data_0219d910 + 0x111c);
}
