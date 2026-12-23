#include <nitro/os_thread.h>

/* Takes the first mutex out of a list and returns it, or NULL if the list is empty. */
OSMutex *OSi_RemoveMutexLinkFromQueue(OSMutexQueue *queue) {
    OSMutex *first = queue->head;

    if (first != NULL) {
        OSMutex *next = first->next;

        queue->head = next;
        if (next != NULL) {
            next->prev = NULL;
        } else {
            queue->tail = NULL;
        }
    }
    return first;
}
