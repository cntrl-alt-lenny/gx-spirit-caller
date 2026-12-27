typedef struct Node_0200fd1c Node_0200fd1c;
struct Node_0200fd1c {
    Node_0200fd1c *next;
    Node_0200fd1c *prev;
    int value;
    unsigned int used : 1;
    unsigned int locked : 1;
    unsigned int skip : 1;
    unsigned int refs : 9;
    unsigned int address : 20;
};

typedef struct {
    int value;
    int size;
    int address;
} Query_0200fd1c;

typedef struct {
    char pad[0x910];
    Node_0200fd1c *head;
} Table_0200fd1c;

extern Table_0200fd1c data_0218dbc8;

Node_0200fd1c *TextureVram_FindReusablePalette(Query_0200fd1c *query) {
    Node_0200fd1c *node;
    int skip;

    for (node = data_0218dbc8.head; node != 0; node = node->next) {
        skip = node->skip;
        if (skip == 0) {
            if (node->value == query->value) {
                return node;
            }
            /* The original tests the same flag again. This branch is unreachable. */
            if (skip != 0) {
                if (query->address == node->address) {
                    return node;
                }
            }
        }
    }
    return 0;
}
