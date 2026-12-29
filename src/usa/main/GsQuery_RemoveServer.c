/* Return one if a server was removed. */
#include "../game/datagrams.h"

int GsQuery_RemoveServer(GsServerQueue *list, GsServer *key) {
    GsServer *prev = 0;
    GsServer *cur  = list->head;

    while (cur != 0) {
        if (cur == key) {
            if (prev != 0) {
                prev->next = cur->next;
            }
            if (list->head == cur) {
                list->head = cur->next;
            }
            if (list->tail == cur) {
                list->tail = prev;
            }
            list->count--;
            return 1;
        }
        prev = cur;
        cur  = cur->next;
    }
    return 0;
}
