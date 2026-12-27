typedef struct node_0207d430 {
    char _pad0[0x4];
    int val;
    char _pad1[0x4];
    struct node_0207d430 *next;
} node_0207d430_t;

typedef struct {
    char _pad[0x24];
    node_0207d430_t *head;
} owner_0207d430_t;

int NNS_FndGetTotalFreeSizeForExpHeap(owner_0207d430_t *p) {
    node_0207d430_t *n = p->head;
    int sum = 0;

    if (n == 0) {
        return 0;
    }
    do {
        sum += n->val;
        n = n->next;
    } while (n != 0);
    return sum;
}
