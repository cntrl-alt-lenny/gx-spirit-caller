#include <nitro/os_sync.h>

extern void *data_021a5204;
extern int data_021a520c;
extern int data_021a5340;

void func_02088d8c(void) {
    if (data_021a5204 == 0) {
        return;
    }
    data_021a5204 = 0;
    OS_SendMessage(&data_021a520c, 0, 1);
    OS_JoinThread(&data_021a5340);
}
