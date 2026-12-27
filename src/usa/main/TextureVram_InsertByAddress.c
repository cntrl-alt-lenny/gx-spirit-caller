typedef struct Node_0200fa90 Node_0200fa90;
struct Node_0200fa90 {
    Node_0200fa90 *next;
    Node_0200fa90 *prev;
    int f8;
    unsigned int key;
};

Node_0200fa90 *TextureVram_InsertByAddress(Node_0200fa90 *node, Node_0200fa90 *at) {
    Node_0200fa90 *next = at->next;

    if (next != 0) {
        unsigned int k = node->key >> 12;
        do {
            if (k < (next->key >> 12)) {
                break;
            }
            at = next;
            next = next->next;
        } while (next != 0);
    }
    if (at != 0) {
        if (node != at) {
            node->prev = at;
            node->next = at->next;
            at->next = node;
        }
        if (node->next != 0) {
            node->next->prev = node;
        }
        return node;
    }
    return 0;
}
