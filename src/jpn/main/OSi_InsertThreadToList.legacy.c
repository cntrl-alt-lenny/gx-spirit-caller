#include "../game/cps.h"
#include "../game/thread_ops.h"
#include <nitro/os_thread.h>

/* Puts a thread into the list of all threads, before those whose priority number is not lower.
 * cur has to be declared before prev and head to match. */
void OSi_InsertThreadToList(OSThread *thread) {
    OSThread *cur;
    OSThread *prev = NULL;
    OSThread *head = gOsThreadInfo.list;

    cur = head;
    while (cur != NULL && cur->priority < thread->priority) {
        prev = cur;
        cur = cur->nextInList;
    }
    if (prev == NULL) {
        thread->nextInList = head;
        gOsThreadInfo.list = thread;
    } else {
        thread->nextInList = prev->nextInList;
        prev->nextInList = thread;
    }
}
