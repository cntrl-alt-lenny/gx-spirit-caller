typedef struct Node {
    struct Node *prev;
    struct Node *next;
} Node;

extern unsigned int func_020905dc(unsigned int mask);
extern unsigned int func_02090624(unsigned int mask);

void func_ov004_02200260(Node *node) {
    unsigned int old = func_020905dc(1);
    node->prev->next = node->next;
    node->next->prev = node->prev;
    node->next = 0;
    node->prev = node->next;
    func_02090624(old);
}
