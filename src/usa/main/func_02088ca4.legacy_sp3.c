#include <nitro/os_sync.h>

extern void *data_021a5124;
extern int data_021a512c;
extern int data_021a5260;

void func_02088ca4(void) {
    if (data_021a5124 == 0) {
        return;
    }
    data_021a5124 = 0;
    OS_SendMessage(&data_021a512c, 0, 1);
    OS_JoinThread(&data_021a5260);
}
