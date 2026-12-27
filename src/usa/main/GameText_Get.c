/* GameText_Get: the game text with the given number. While the text files are
 * in memory it is found through their offset table; otherwise its two offsets
 * and then the text itself are read from the card into data_0219a868. */

#include <nitro/fs.h>
#include <nitro/os_cache.h>

#include "../game/card_data.h"

extern int data_0219a868[];
extern char data_020c6a14[]; /* "bin/GAME_Indx_#.bin" */
extern char data_020c6a28[]; /* "bin/GAME_Text_#.bin" */
extern int LocalizedFile_Open(void *file, const char *path);
extern int File_Read(void *file, void *dst, int length);

char *GameText_Get(int id) {
    char file[0x48];
    unsigned int offset, size;

    if (gCardData.cards->gameText == 0) {
        offset = id * sizeof(int);
        FS_InitFile(file);
        LocalizedFile_Open(file, data_020c6a14);
        FS_SeekFile(file, offset, 0);
        DC_FlushRange(data_0219a868, 0x400);
        File_Read(file, data_0219a868, 2 * sizeof(int));
        FS_CloseFile(file);

        offset = data_0219a868[0];
        size = data_0219a868[1] - offset;
        FS_InitFile(file);
        LocalizedFile_Open(file, data_020c6a28);
        FS_SeekFile(file, offset, 0);
        DC_FlushRange(data_0219a868, 0x400);
        File_Read(file, data_0219a868, size);
        FS_CloseFile(file);
        return (char *)data_0219a868;
    }
    return gCardData.cards->gameText + gCardData.cards->gameOffsets[id];
}
