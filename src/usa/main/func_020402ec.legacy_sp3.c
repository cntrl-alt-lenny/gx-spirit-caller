#include <nitro/os_sync.h>

extern char *data_0219d8f4;

void func_020402ec(void) {
    if (*(int *)(data_0219d8f4 + 0x1000 + 0x384) == 0) {
        return;
    }
    OS_JoinThread(data_0219d8f4 + 0x1318);
}
