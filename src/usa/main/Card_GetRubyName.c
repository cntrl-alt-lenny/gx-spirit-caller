#include <nitro/fs.h>
#include <nitro/os_cache.h>

#include "../game/card_data.h"
extern char gCardRubyIndexPath[];
extern char gCardRubyNamesPath[];
extern int gTextReadBuffer[];
/* An open file of game/file_system.h, which cannot be included here. */
typedef struct FsFile { char unk00[0x48]; } FsFile;
extern int File_Read(FsFile *file, void *dst, int length);

/* Only Japanese has a separate file for names with readings. */
char *Card_GetRubyName(int id) {
    FsFile file;
    int offset;
    int start;
    int length;

    if (gCardData.cards->language != 0) {
        return Card_GetName(id);
    }
    offset = Card_GetIndex(id) * sizeof(TextOffsets);
    FS_InitFile(&file);
    FS_OpenFile(&file, gCardRubyIndexPath);
    FS_SeekFile(&file, offset, 0);
    DC_FlushRange(gTextReadBuffer, 0x200);
    File_Read(&file, gTextReadBuffer, 12);
    FS_CloseFile(&file);
    start = gTextReadBuffer[0];
    length = gTextReadBuffer[2] - start;
    FS_InitFile(&file);
    FS_OpenFile(&file, gCardRubyNamesPath);
    FS_SeekFile(&file, start, 0);
    DC_FlushRange(gTextReadBuffer, 0x200);
    File_Read(&file, gTextReadBuffer, length);
    FS_CloseFile(&file);
    return (char *)gTextReadBuffer;
}
