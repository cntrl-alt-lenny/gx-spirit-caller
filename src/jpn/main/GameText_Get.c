/* GameText_Get: the game text with the given number. While the text files are
 * in memory it is found through their offset table; otherwise its two offsets
 * and then the text itself are read from the card into gTextReadBuffer. */

#include <nitro/fs.h>
#include <nitro/os_cache.h>

#include "../game/card_data.h"

extern int gTextReadBuffer[];
extern char gGameTextIndexPath[]; /* "bin/GAME_Indx_#.bin" */
extern char gGameTextPath[]; /* "bin/GAME_Text_#.bin" */
/* An open file of game/file_system.h, which cannot be included here. */
typedef struct FsFile { char unk00[0x48]; } FsFile;
extern int LocalizedFile_Open(void *file, const char *path);
extern int File_Read(FsFile *file, void *dst, int length);

char *GameText_Get(int id) {
    FsFile file;
    unsigned int offset, size;

    if (gCardData.cards->gameText == 0) {
        offset = id * sizeof(int);
        FS_InitFile(&file);
        LocalizedFile_Open(&file, gGameTextIndexPath);
        FS_SeekFile(&file, offset, 0);
        DC_FlushRange(gTextReadBuffer, 0x400);
        File_Read(&file, gTextReadBuffer, 2 * sizeof(int));
        FS_CloseFile(&file);

        offset = gTextReadBuffer[0];
        size = gTextReadBuffer[1] - offset;
        FS_InitFile(&file);
        LocalizedFile_Open(&file, gGameTextPath);
        FS_SeekFile(&file, offset, 0);
        DC_FlushRange(gTextReadBuffer, 0x400);
        File_Read(&file, gTextReadBuffer, size);
        FS_CloseFile(&file);
        return (char *)gTextReadBuffer;
    }
    return gCardData.cards->gameText + gCardData.cards->gameOffsets[id];
}
