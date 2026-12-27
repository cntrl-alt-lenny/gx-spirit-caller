/* Unlinks target from a doubly linked list; returns it, or 0 if it is not there.
 * Matches only with `break`; `return cur` adds a second exit. */
typedef struct Node {
    char _pad00[0x7c];
    struct Node *prev; /* +0x7c */
    struct Node *next; /* +0x80 */
} Node;

typedef struct List {
    Node *head; /* +0x00 */
    Node *tail; /* +0x04 */
} List;

Node *OSi_RemoveSpecifiedLinkFromQueue(List *list, Node *target) {
    Node *cur = list->head;
    while (cur != 0) {
        Node *next = cur->next;

        if (cur == target) {
            Node *prev = cur->prev;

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
