#include "../game/card_data.h"
#include "../game/memory.h"

void MonsterPicture_FreeIndex(void) {
    MonsterPictureEntry *entries = gCardData.pictures->entries;

    if (entries == 0) {
        return;
    }
    Memory_FreeBlock(entries);
    gCardData.pictures->entries = 0;
}
