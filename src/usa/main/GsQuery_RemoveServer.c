/* GsQuery_RemoveServer — singly-linked-list unlink by key.
 * head/tail/count live at [r0+0], [r0+4], [r0+8]; node->next at +0x20.
 * Walk from head keeping prev (r2); when node==key (r1): splice
 * prev->next=node->next (if prev), fix head if head==node, fix tail to
 * prev if tail==node, count--, return 1. Not found -> 0.
 * NOTE: this one was shipped as .s (reg-alloc wall). The exact
 * predicated reload sequence (ldr r1,[r0] twice, cmp head==node /
 * tail==node) is the risky part.
 */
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
