#include <nitro/os_thread.h>

/* Takes the first thread out of a queue and returns it, or NULL if the queue is empty. Only the
 * last thread to leave has its queue pointer cleared here. */
OSThread *OSi_RemoveLinkFromQueue(OSThreadQueue *queue) {
    OSThread *first = queue->head;

    if (first != NULL) {
        OSThread *next = first->next;

        queue->head = next;
        if (next != NULL) {
            next->prev = NULL;
        } else {
            queue->tail = NULL;
            first->queue = NULL;
        }
    }
    return first;
}
