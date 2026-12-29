#include "../game/card_file_data.h"
#include "../game/card_properties.h"
#include "../game/memory.h"
#include "../game/card_data.h"

#include <nitro/fs.h>
#include <nitro/os_cache.h>

/* An open file of game/file_system.h, which cannot be included here. */
#include "../game/fs_file.h"

void *Card_LoadTexture128(int id) {
    FsFile file;
    int index = Card_GetIndex(id);
    int *offsets = gCardData.cards->textureOffsets + index;
    int start = offsets[0];
    int length = offsets[1] - start;
    void *texture;

    FS_InitFile(&file);
    FS_OpenFile(&file, gCardTexture128Path);
    texture = Memory_AllocForGroup(length, 4, 0);
    FS_SeekFile(&file, start, 0);
    File_Read(&file, texture, length);
    FS_CloseFile(&file);
    DC_StoreRange(texture, length);
    return texture;
}
