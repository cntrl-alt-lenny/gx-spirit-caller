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
extern void func_02031ab0(Queue *q, Node *n);
extern void func_02031b38(Queue *q, Node *n);
extern Queue data_0219adcc[];
unsigned long long func_02031c1c(Node *node, unsigned long long flags, void (*on_run)(Node *), int (*check)(Node *)) {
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
        func_02031ab0(&data_0219adcc[index], node);
    } else {
        func_02031b38(&data_0219adcc[index], node);
    }
    return node->id;
}
