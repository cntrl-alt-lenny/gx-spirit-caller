typedef struct Node_0200fc78 Node_0200fc78;
struct Node_0200fc78 {
    Node_0200fc78 *next;
    Node_0200fc78 *prev;
    int value;
    unsigned int flagsAndAddress;
};

typedef struct {
    signed char type;
    char pad[0x17];
    int address;
} Query_0200fc78;

typedef struct {
    char pad[0x1900];
    Node_0200fc78 *buckets[3];
    Node_0200fc78 *special;
    Node_0200fc78 *palettes;
    unsigned int count;
} Table_0200fc78;

extern Table_0200fc78 data_0218cbc8;

Node_0200fc78 *TextureVram_FindTextureByAddress(Query_0200fc78 *query) {
    Table_0200fc78 *table = &data_0218cbc8;
    Node_0200fc78 *node;
    unsigned int i;

    /* Type 5 textures have their own list outside the address ranges. */
    if (query->type == 5) {
        for (node = table->special; node != 0; node = node->next) {
            if (query->address == (node->flagsAndAddress >> 12)) {
                return node;
            }
        }
    } else {
        for (i = 0; i < table->count; i++) {
            for (node = table->buckets[i]; node != 0; node = node->next) {
                if (query->address == (node->flagsAndAddress >> 12)) {
                    return node;
                }
            }
        }
    }
    return 0;
}
