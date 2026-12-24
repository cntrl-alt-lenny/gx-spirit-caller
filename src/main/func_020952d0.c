/* func_020952d0: unlocks the mutex data_021a6734. */
#include <nitro/os_sync.h>

extern char data_021a6734[];

void func_020952d0(void) {
    OS_UnlockMutex(data_021a6734);
}
