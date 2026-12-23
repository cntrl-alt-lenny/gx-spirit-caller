#include <nitro/os_thread.h>

/* Adds a mutex at the end of the list of those that the thread holds. */
void OSi_EnqueueTail(OSThread *thread, OSMutex *mutex) {
    OSMutex *last = thread->mutexes.tail;

    if (last == NULL) {
        thread->mutexes.head = mutex;
    } else {
        last->next = mutex;
    }
    mutex->prev = last;
    mutex->next = NULL;
    thread->mutexes.tail = mutex;
}
