typedef struct Node Node;
struct Node {
    Node *prev;
    Node *next;
    void (*on_run)(Node *);
    int (*check)(Node *);
    unsigned long long id;
    char pad[0x14];
    unsigned int flags;
};
typedef struct Queue {
    Node head;
    Node pending;
    unsigned int mask;
} Queue;
extern void func_02031a5c(Queue *q, Node *n);
extern void func_02031ae4(Queue *q, Node *n);
extern Queue data_0219acec[];
unsigned long long func_02031bc8(Node *node, unsigned long long flags, void (*on_run)(Node *), int (*check)(Node *)) {
    unsigned int index;
    index = flags >> 56;
    if (index == 0)
        index = 6;
    else
        index--;
    node->flags = (unsigned int)flags;
    node->on_run = on_run;
    node->check = check;
    if (flags & 0x100000000ull) {
        func_02031a5c(&data_0219acec[index], node);
    } else {
        func_02031ae4(&data_0219acec[index], node);
    }
    return node->id;
}
