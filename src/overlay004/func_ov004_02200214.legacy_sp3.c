typedef struct Node {
    struct Node *next;
    struct Node *prev;
} Node;

typedef struct {
    char unk0[8];
    Node list;
} Owner;

extern void func_ov004_02200224(Node *list, Node *node);

void func_ov004_02200214(Owner *owner, Node *node) {
    func_ov004_02200224(&owner->list, node);
}
