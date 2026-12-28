#include "../game/card_data.h"

#include <nitro/fs.h>
#include <nitro/os_cache.h>

extern char gCardTexture128Path[];
extern void *Task_PostLocked(int size, int alignment, int group);
/* An open file of game/file_system.h, which cannot be included here. */
typedef struct FsFile { unsigned char unk00[0x48]; } FsFile;
extern int File_Read(FsFile *file, void *dst, int length);

void *Card_LoadTexture128(int id) {
    FsFile file;
    int index = Card_GetIndex(id);
    int *offsets = gCardData.cards->textureOffsets + index;
    int start = offsets[0];
    int length = offsets[1] - start;
    void *texture;

    FS_InitFile(&file);
    FS_OpenFile(&file, gCardTexture128Path);
    texture = Task_PostLocked(length, 4, 0);
    FS_SeekFile(&file, start, 0);
    File_Read(&file, texture, length);
    FS_CloseFile(&file);
    DC_StoreRange(texture, length);
    return texture;
}
