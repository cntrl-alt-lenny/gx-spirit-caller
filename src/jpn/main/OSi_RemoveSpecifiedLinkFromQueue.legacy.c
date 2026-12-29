/* Unlinks target from a doubly linked list; returns it, or 0 if it is not there.
 * Matches only with `break`; `return cur` adds a second exit. */
#include "../game/thread_ops.h"
#include <nitro/os_thread.h>

OSThread *OSi_RemoveSpecifiedLinkFromQueue(OSThreadQueue *list, OSThread *target) {
    OSThread *cur = list->head;
    while (cur != 0) {
        OSThread *next = cur->next;

        if (cur == target) {
            OSThread *prev = cur->prev;

            if (list->head == cur) {
                list->head = next;
            } else {
                prev->next = next;
            }
            if (list->tail == cur) {
                list->tail = prev;
            } else {
                next->prev = prev;
            }
            break;
        }
        cur = next;
    }
    return cur;
}
