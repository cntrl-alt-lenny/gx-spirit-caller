/* Inserts node into a singly linked list, ascending by unsigned key.
 * cur has to be declared before prev and head to match. */
extern char gOsThreadInfo[];

typedef struct Node {
    char _pad00[0x68];
    struct Node *next;
    char _pad6c[0x70 - 0x6c];
    unsigned int key;
} Node;

void OSi_InsertThreadToList(Node *node) {
    Node *cur;
    Node *prev = 0;
    Node *head = *(Node **)(gOsThreadInfo + 0x8);

    cur = head;
    while (cur != 0 && cur->key < node->key) {
        prev = cur;
        cur = cur->next;
    }
    if (prev == 0) {
        node->next = head;
        *(Node **)(gOsThreadInfo + 0x8) = node;
    } else {
        node->next = prev->next;
        prev->next = node;
    }
}
