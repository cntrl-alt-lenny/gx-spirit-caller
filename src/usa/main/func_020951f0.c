/* func_020951f0: locks the mutex data_021a6654. */
#include <nitro/os_sync.h>

extern char data_021a6654[];

void func_020951f0(void) {
    OS_LockMutex(data_021a6654);
}
