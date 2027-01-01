#include "game/card_file_data.h"
#include "game/card_properties.h"
#include "game/save.h"
#include "game/memory.h"
#include <nitro/fs.h>
#include <nitro/os_cache.h>

#include "game/fs_file.h"

/* The file holds one picture of 0x640 bytes for row 0, then one of 0x434 bytes for each card. */
#define SMALL_PICTURE_SIZE 0x434
#define FIRST_PICTURE_SIZE 0x640

/* Loads the small picture of a card into a new block and sets bit 1 of the card's mark. */
void *Card_LoadSmallPicture(int id) {
    FsFile file;
    int offset;
    int index = Card_GetIndex(id);
    int size;
    int firstExtra;
    void *picture;

    if (index > 0) {
        firstExtra = FIRST_PICTURE_SIZE - SMALL_PICTURE_SIZE;
    } else {
        firstExtra = 0;
    }
    offset = index * SMALL_PICTURE_SIZE;
    size = index > 0 ? SMALL_PICTURE_SIZE : FIRST_PICTURE_SIZE;
    FS_InitFile(&file);
    FS_OpenFile(&file, gCardSmallPicturesPath);
    picture = Memory_AllocForGroup(size, 4, 0);
    FS_SeekFile(&file, offset + firstExtra, 0);
    File_Read(&file, picture, size);
    FS_CloseFile(&file);
    DC_StoreRange(picture, size);
    gSave.cardMarks[index] |= 1 << CARD_MARK_PICTURE_LOADED;
    return picture;
}
