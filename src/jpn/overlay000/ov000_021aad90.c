#include "../game/ov000_story.h"

void Ov000_FreeBlockList(void) {
    ListedBlock *block = gOv000_BlockList;

    while (block != 0) {
        ListedBlock *next = block->next;

        Memory_FreeBlock(block);
        block = next;
    }
}
