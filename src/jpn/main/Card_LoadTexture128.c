#include "../game/card_data.h"

#include <nitro/fs.h>
#include <nitro/os_cache.h>

extern char data_020c69e8[];
extern void *Task_PostLocked(int size, int alignment, int group);
extern int File_Read(void *file, void *dst, int length);

void *Card_LoadTexture128(int id) {
    unsigned char file[0x48];
    int index = Card_GetIndex(id);
    int *offsets = gCardData.cards->textureOffsets + index;
    int start = offsets[0];
    int length = offsets[1] - start;
    void *texture;

    FS_InitFile(file);
    FS_OpenFile(file, data_020c69e8);
    texture = Task_PostLocked(length, 4, 0);
    FS_SeekFile(file, start, 0);
    File_Read(file, texture, length);
    FS_CloseFile(file);
    DC_StoreRange(texture, length);
    return texture;
}
