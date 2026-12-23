#include <nitro/os_sync.h>

extern void *OSi_RemoveMutexLinkFromQueue(void *queue);

void OSi_UnlockAllMutex(void *self) {
    void *queue;
    if (*(int *)((char *)self + 0x88) == 0) {
        return;
    }
    queue = (char *)self + 0x88;
    do {
        void *obj = OSi_RemoveMutexLinkFromQueue(queue);
        *(int *)((char *)obj + 0xc) = 0;
        *(int *)((char *)obj + 0x8) = 0;
        OS_WakeupThread(obj);
    } while (*(int *)((char *)self + 0x88) != 0);
}
