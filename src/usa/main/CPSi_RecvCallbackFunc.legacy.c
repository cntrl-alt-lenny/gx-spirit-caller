#include <nitro/os_sync.h>

extern void *volatile gCpsReceiveWaitThread;
extern void put_in_buffer(void *source, void *destination, unsigned char *packet,
                          unsigned int size, void *data, unsigned int dataSize);

/* Stores a received frame and wakes the thread that waits for one. */
void CPSi_RecvCallbackFunc(void *source, void *destination, unsigned char *packet,
                           unsigned int size) {
    put_in_buffer(source, destination, packet, size, 0, 0);
    if (gCpsReceiveWaitThread == 0) {
        return;
    }
    if (OS_IsThreadTerminated(gCpsReceiveWaitThread) == 0) {
        OS_WakeupThreadDirect(gCpsReceiveWaitThread);
    }
}
