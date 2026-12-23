#include <nitro/os_thread.h>

/* Takes a mutex out of the list of those that the thread holds. */
void OSi_DequeueItem(OSThread *thread, OSMutex *mutex) {
    OSMutex *next = mutex->next;
    OSMutex *prev = mutex->prev;

    if (next == NULL) {
        thread->mutexes.tail = prev;
    } else {
        next->prev = prev;
    }
    if (prev == NULL) {
        thread->mutexes.head = next;
    } else {
        prev->next = next;
    }
}
