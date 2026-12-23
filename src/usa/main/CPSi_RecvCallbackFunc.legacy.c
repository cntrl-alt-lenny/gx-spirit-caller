/* CPSi_RecvCallbackFunc: forward four arguments to put_in_buffer (plus two zeros),
 * then, if the handle in data_0219ee40 is set and OS_IsThreadTerminated reports 0,
 * run OS_WakeupThreadDirect on it (the handle is re-read at each use). */
#include <nitro/os_sync.h>

extern void *volatile data_0219ee40;
extern void put_in_buffer(int a, int b, int c, int d, int e, int f);

void CPSi_RecvCallbackFunc(int a, int b, int c, int d) {
    put_in_buffer(a, b, c, d, 0, 0);
    if (data_0219ee40 == 0) {
        return;
    }
    if (OS_IsThreadTerminated(data_0219ee40) == 0) {
        OS_WakeupThreadDirect(data_0219ee40);
    }
}
