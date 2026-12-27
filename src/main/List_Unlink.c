typedef struct list_node {
    struct list_node *prev;
    struct list_node *next;
} ListNode;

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
