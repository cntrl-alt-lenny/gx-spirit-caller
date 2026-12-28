#include "game/model_palette.h"

typedef struct Node_0200fd1c Node_0200fd1c;
struct Node_0200fd1c {
    Node_0200fd1c *next;
    Node_0200fd1c *prev;
    const void *source;
    unsigned int used : 1;
    unsigned int locked : 1;
    unsigned int skip : 1;
    unsigned int refs : 9;
    unsigned int address : 20;
};

typedef struct {
    char pad[0x910];
    Node_0200fd1c *head;
} Table_0200fd1c;

extern Table_0200fd1c data_0218dbc8;

Node_0200fd1c *TextureVram_FindReusablePalette(ModelPalette *query) {
    Node_0200fd1c *node;
    int skip;

    for (node = data_0218dbc8.head; node != 0; node = node->next) {
        skip = node->skip;
        if (skip == 0) {
            if (node->source == query->colours) {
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
