#include "../game/card_data.h"
#include "../game/scene2d.h"

extern char data_020c6a78[];

void MonsterPicture_LoadIndex(void) {
    MonsterPictureEntry *entries;

    MonsterPicture_FreeIndex();
    entries = File_Load(data_020c6a78, 4, 0);
    gCardData.pictures->entries = entries;
}
