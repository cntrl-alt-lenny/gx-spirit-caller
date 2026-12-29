#include "../game/card_data.h"
#include "../game/memory.h"

void PackText_Free(void) {
    if (gCardData.packs->offsets != 0) {
        Memory_FreeBlock(gCardData.packs->offsets);
        gCardData.packs->offsets = 0;
    }
    if (gCardData.packs->names != 0) {
        Memory_FreeBlock(gCardData.packs->names);
        gCardData.packs->names = 0;
    }
    if (gCardData.packs->text != 0) {
        Memory_FreeBlock(gCardData.packs->text);
        gCardData.packs->text = 0;
    }
}
