#include "../game/card_data.h"

#include <nitro/fs.h>
#include <nitro/os_cache.h>

extern char gCardDescPath[];
extern char gTextReadBuffer[];

/* An open file of game/file_system.h, which cannot be included here. */
typedef struct FsFile { char unk00[0x48]; } FsFile;

extern int LocalizedFile_Open(void *file, void *path);
extern int File_Read(FsFile *file, void *dst, int length);

void *Card_ReadText(int card) {
    FsFile file;
    int index = Card_GetIndex(card);
    TextOffsets *offsets = &gCardData.cards->offsets[index];
    int start = offsets->text;
    int length = offsets[1].text - start;

    FS_InitFile(&file);
    LocalizedFile_Open(&file, gCardDescPath);
    FS_SeekFile(&file, start, 0);
    DC_FlushRange(gTextReadBuffer, 0x400);
    File_Read(&file, gTextReadBuffer, length);
    FS_CloseFile(&file);

    return gTextReadBuffer;
}
