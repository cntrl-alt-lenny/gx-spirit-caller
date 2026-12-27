#include <nitro/os_sync.h>

extern char *data_0219d910;
extern void *data_0219d91c;
extern void func_02041e50(void *self);
extern void func_02040384(void);

void DwcNetCheck_StopWorker(void) {
    if (data_0219d910 == 0) {
        return;
    }
    if (data_0219d91c != 0) {
        func_02041e50(data_0219d91c);
    }
    func_02040384();
    if (*(int *)(data_0219d910 + 0x1188) != 0) {
        OS_JoinThread(data_0219d910 + 0x111c);
    }
    *(int *)(data_0219d910 + 0x1004) = -7;
}
