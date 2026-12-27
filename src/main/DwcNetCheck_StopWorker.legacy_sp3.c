#include <nitro/os_sync.h>

extern char *data_0219d9f0;
extern void *data_0219d9fc;
extern void func_02041ea0(void *self);
extern void func_020403d4(void);

void DwcNetCheck_StopWorker(void) {
    if (data_0219d9f0 == 0) {
        return;
    }
    if (data_0219d9fc != 0) {
        func_02041ea0(data_0219d9fc);
    }
    func_020403d4();
    if (*(int *)(data_0219d9f0 + 0x1188) != 0) {
        OS_JoinThread(data_0219d9f0 + 0x111c);
    }
    *(int *)(data_0219d9f0 + 0x1004) = -7;
}
