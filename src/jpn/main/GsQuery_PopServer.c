/* GsQuery_PopServer: pop-front of an intrusive singly-linked list. Returns
 * the popped node (or NULL if empty); clears the tail pointer when the
 * list becomes empty and decrements the count. */

#include "../game/datagrams.h"

GsServer *GsQuery_PopServer(GsServerQueue *list) {
    GsServer *volatile *head = &list->head;
    GsServer *node = *head;
    if (node != 0) {
        *head = node->next;
        if (*head == 0) {
            list->tail = 0;
        }
        list->count -= 1;
    }
    return node;
}
