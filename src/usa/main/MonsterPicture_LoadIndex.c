#include "../game/card_file_data.h"
#include "../game/card_properties.h"
#include "../game/card_data.h"
#include "../game/scene2d.h"

void MonsterPicture_LoadIndex(void) {
    MonsterPictureEntry *entries;

    MonsterPicture_FreeIndex();
    entries = File_Load(gMonsterPictureIndexPath, 4, 0);
    gCardData.pictures->entries = entries;
}
