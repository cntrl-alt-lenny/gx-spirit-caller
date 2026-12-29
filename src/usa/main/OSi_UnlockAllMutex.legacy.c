#include "../game/thread_ops.h"
#include <nitro/os_sync.h>
#include <nitro/os_thread.h>

extern OSMutex *OSi_RemoveMutexLinkFromQueue(OSMutexQueue *queue);

/* Frees all mutexes that the thread holds, however often it has locked them. */
void OSi_UnlockAllMutex(OSThread *thread) {
    OSMutexQueue *queue;

    if (thread->mutexes.head == NULL) {
        return;
    }
    queue = &thread->mutexes;
    do {
        OSMutex *mutex = OSi_RemoveMutexLinkFromQueue(queue);

        mutex->count = 0;
        mutex->thread = NULL;
        OS_WakeupThread(&mutex->waiting);
    } while (thread->mutexes.head != NULL);
}
