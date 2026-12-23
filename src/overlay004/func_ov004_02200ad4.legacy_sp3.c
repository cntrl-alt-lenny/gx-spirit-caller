typedef unsigned char u8;

typedef struct Node {
    struct Node *prev;
    struct Node *next;
    int arg8;
    int argC;
    u8 priority;
    u8 flag;
} Node;

typedef struct Entry {
    void *pool;
    char pad4[0xc];
    Node *head;
    char pad14[0x2c];
} Entry;

extern Entry *data_ov004_02293cec;
extern unsigned int func_020905dc(unsigned int mask);
extern unsigned int func_02090624(unsigned int mask);
extern Node *func_ov004_021fe914(void *pool);
extern void func_ov004_02200224(Node *at, Node *node);

Node *func_ov004_02200ad4(int index, int a, int b, unsigned int priority, u8 flag) {
    Node *node;
    Node *it;
    unsigned int irq;

    node = func_ov004_021fe914(data_ov004_02293cec[index].pool);
    node->arg8 = a;
    node->argC = b;
    node->priority = priority;
    node->flag = flag;
    irq = func_020905dc(1);
    for (it = data_ov004_02293cec[index].head;; it = it->next) {
        if (priority < it->priority) {
            func_ov004_02200224(it, node);
            break;
        }
    }
    func_02090624(irq);
    return node;
}
