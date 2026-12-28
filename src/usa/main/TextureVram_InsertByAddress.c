#include "../game/object3d.h"

/* Puts the block into the list that `after` is in, behind the last block from there on whose address
 * is not higher. */
VramBlock *TextureVram_InsertByAddress(VramBlock *block, VramBlock *after) {
    VramBlock *next = after->next;

    if (next != 0) {
        u32 address = block->address;
        do {
            if (address < next->address) {
                break;
            }
            after = next;
            next = next->next;
        } while (next != 0);
    }
    if (after != 0) {
        if (block != after) {
            block->prev = after;
            block->next = after->next;
            after->next = block;
        }
        if (block->next != 0) {
            block->next->prev = block;
        }
        return block;
    }
    return 0;
}
