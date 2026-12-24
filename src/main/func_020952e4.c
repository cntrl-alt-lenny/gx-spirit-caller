/* func_020952e4: locks the mutex data_021a6734. */
#include <nitro/os_sync.h>

extern char data_021a6734[];

void func_020952e4(void) {
    OS_LockMutex(data_021a6734);
}
