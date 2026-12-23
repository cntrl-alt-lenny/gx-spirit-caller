typedef struct Node {
    struct Node *next;
    struct Node *prev;
} Node;

extern unsigned int func_020905dc(unsigned int mask);
extern unsigned int func_02090624(unsigned int mask);

void func_ov004_02200224(Node *list, Node *node) {
    unsigned int old = func_020905dc(1);
    list->next->prev = node;
    node->next = list->next;
    node->prev = list;
    list->next = node;
    func_02090624(old);
}
