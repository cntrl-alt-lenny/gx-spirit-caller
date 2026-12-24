/* func_020951dc: unlocks the mutex data_021a6654. */
#include <nitro/os_sync.h>

extern char data_021a6654[];

void func_020951dc(void) {
    OS_UnlockMutex(data_021a6654);
}
