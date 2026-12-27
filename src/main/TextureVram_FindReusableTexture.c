typedef struct Node_0200fb18 Node_0200fb18;
struct Node_0200fb18 {
    Node_0200fb18 *next;
    Node_0200fb18 *prev;
    int value;
    unsigned int used : 1;
    unsigned int locked : 1;
    unsigned int skip : 1;
    unsigned int rest : 29;
};

typedef struct {
    signed char type;
    char pad[7];
    int value;
} Query_0200fb18;

typedef struct {
    char pad[0x1900];
    Node_0200fb18 *buckets[3];
    Node_0200fb18 *special;
    Node_0200fb18 *palettes;
    unsigned int count;
} Table_0200fb18;

extern Table_0200fb18 data_0218cbc8;

Node_0200fb18 *TextureVram_FindReusableTexture(Query_0200fb18 *query) {
    Table_0200fb18 *table = &data_0218cbc8;
    Node_0200fb18 *node;
    unsigned int i;

    /* Type 5 textures have their own list outside the address ranges. */
    if (query->type == 5) {
        for (node = table->special; node != 0; node = node->next) {
            if (node->skip == 0 && node->value == query->value) {
                return node;
            }
        }
    } else {
        for (i = 0; i < table->count; i++) {
            for (node = table->buckets[i]; node != 0; node = node->next) {
                if (node->skip == 0 && node->value == query->value) {
                    return node;
                }
            }
        }
    }
    return 0;
}
