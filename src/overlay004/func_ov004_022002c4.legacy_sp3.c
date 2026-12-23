struct Node {
    int unk_00;
    struct Node **unk_04;
    struct Node *unk_08;
    int unk_0c;
};

extern struct Node *func_ov004_021ff9a0(int size, int align);

struct Node *func_ov004_022002c4(void) {
    struct Node *node = func_ov004_021ff9a0(0x10, 4);

    node->unk_00 = 0;
    node->unk_04 = &node->unk_08;
    node->unk_08 = node;
    node->unk_0c = 0;
    return node;
}
