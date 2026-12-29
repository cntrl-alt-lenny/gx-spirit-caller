#include "../game/object3d.h"

typedef struct {
    char pad[0x910];
    VramBlock *head;
} Table_0200fd1c;

extern Table_0200fd1c data_0218dae8;

VramBlock *TextureVram_FindReusablePalette(ModelPalette *query) {
    VramBlock *node;
    int skip;

    for (node = data_0218dae8.head; node != 0; node = node->next) {
        skip = node->notShared;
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
