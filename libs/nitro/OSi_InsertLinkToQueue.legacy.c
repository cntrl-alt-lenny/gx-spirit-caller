#include <nitro/os_thread.h>

/* Puts a thread into a queue, behind all threads whose priority number is not higher than its
 * own. Does nothing if it meets the thread there already. */
void OSi_InsertLinkToQueue(OSThreadQueue *queue, OSThread *thread) {
    OSThread *after = queue->head;
    OSThread *before;

    while (after != NULL && after->priority <= thread->priority) {
        if (after == thread) {
            return;
        }
        after = after->next;
    }

    if (after == NULL) {
        before = queue->tail;
        if (before == NULL) {
            queue->head = thread;
        } else {
            before->next = thread;
        }
        thread->prev = before;
        thread->next = NULL;
        queue->tail = thread;
    } else {
        before = after->prev;
        if (before == NULL) {
            queue->head = thread;
        } else {
            before->next = thread;
        }
        thread->prev = before;
        thread->next = after;
        after->prev = thread;
    }
}
