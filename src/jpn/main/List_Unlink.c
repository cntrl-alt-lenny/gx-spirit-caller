#include "game/list_node.h"

int List_Unlink(ListNode *node) {
    ListNode *next = node->next;
    ListNode *prev = node->prev;

    if (next) {
        next->prev = prev;
    }
    if (prev) {
        prev->next = next;
    }
    return 0;
}
