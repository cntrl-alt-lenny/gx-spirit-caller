typedef struct Node0200fdc0 {
    struct Node0200fdc0 *next;
    char pad[0x8];
    unsigned int fieldc;
} Node0200fdc0;

typedef struct {
    char pad[0x910];
    Node0200fdc0 *head;
} Data0218dbc8;

typedef struct {
    char pad[0x8];
    int field8;
} Arg0200fdc0;

extern Data0218dbc8 data_0218dbc8;

Node0200fdc0 *TextureVram_FindPaletteByAddress(Arg0200fdc0 *entry) {
    Node0200fdc0 *node = data_0218dbc8.head;
    int key;

    if (node == 0) {
        goto notfound;
    }
    key = entry->field8;
    do {
        if (key == (int)(node->fieldc >> 12)) {
            return node;
        }
        node = node->next;
    } while (node != 0);
notfound:
    return 0;
}
