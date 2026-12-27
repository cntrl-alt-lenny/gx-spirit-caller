#include <nitro/os_sync.h>

extern void *volatile data_0219ef20;
extern void put_in_buffer(int a, int b, int packet, int size, int extra, int extra_size);

void CPSi_RecvCallbackFunc(int a, int b, int c, int d) {
    put_in_buffer(a, b, c, d, 0, 0);
    if (data_0219ef20 == 0) {
        return;
    }
    if (OS_IsThreadTerminated(data_0219ef20) == 0) {
        OS_WakeupThreadDirect(data_0219ef20);
    }
}
