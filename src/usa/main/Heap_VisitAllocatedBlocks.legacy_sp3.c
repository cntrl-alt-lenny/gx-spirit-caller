typedef void (*fn_0207d320_t)(void *data, void *head, int arg);

typedef struct node_0207d320 {
    char                    _pad[0xc];
    struct node_0207d320   *next;       /* +0xc */
} node_0207d320_t;

typedef struct {
    char               _pad[0x2c];
    node_0207d320_t   *first;           /* +0x2c */
} head_0207d320_t;

void Heap_VisitAllocatedBlocks(head_0207d320_t *head, fn_0207d320_t fn, int arg) {
    node_0207d320_t *n = head->first;
    if (n == 0) return;
    do {
        node_0207d320_t *next = n->next;
        fn((char *)n + 0x10, head, arg);
        n = next;
    } while (n != 0);
}
