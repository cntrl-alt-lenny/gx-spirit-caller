/* TextureVram_FindPaletteBySource: walk the list whose head is at data_0218dbc8+0x910,
 * returning the node whose key (@8) equals the arg's first word. */
typedef struct Node {
    struct Node *next;
    int pad;
    int key;
} Node;

extern char data_0218dbc8;

Node *TextureVram_FindPaletteBySource(int *arg) {
    Node *n = *(Node **)(&data_0218dbc8 + 0x910);

    if (n != 0) {
        int k = arg[0];

        do {
            if (n->key == k) {
                return n;
            }
            n = n->next;
        } while (n != 0);
    }
    return 0;
}
