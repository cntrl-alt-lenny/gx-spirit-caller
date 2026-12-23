#include <nitro/os_sync.h>

extern char *data_0219d9d4;

void func_0204033c(void) {
    if (*(int *)(data_0219d9d4 + 0x1000 + 0x384) == 0) {
        return;
    }
    OS_JoinThread(data_0219d9d4 + 0x1318);
}
