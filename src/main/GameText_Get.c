/* GameText_Get: the game text with the given number. While the text files are
 * in memory it is found through their offset table; otherwise its two offsets
 * and then the text itself are read from the card into data_0219a948. */

/* An open file: FS_InitFile clears it, and lo, hi and cur are its first,
 * last and current position on the card. */
#include <nitro/fs.h>
#include <nitro/os_cache.h>

typedef struct { int state[8]; char pad20[4]; int lo, hi, cur; char pad30[0x18]; } File;
typedef struct { char pad[0x18]; int *offsets; char *text; } Texts;

extern Texts *gCardData;
extern int data_0219a948[];
extern char data_020c6af4[]; /* "bin/GAME_Indx_#.bin" */
extern char data_020c6b08[]; /* "bin/GAME_Text_#.bin" */
extern int LocalizedFile_Open(void *file, const char *name);
extern int File_Read(File *file, void *buf, int len);

char *GameText_Get(int id) {
    File file;
    unsigned int offset, size;

    if (gCardData->text == 0) {
        offset = id * 4;
        FS_InitFile(&file);
        LocalizedFile_Open(&file, data_020c6af4);
        FS_SeekFile(&file, offset, 0);
        DC_FlushRange(data_0219a948, 0x400);
        File_Read(&file, data_0219a948, 8);
        FS_CloseFile(&file);

        offset = data_0219a948[0];
        size = data_0219a948[1] - offset;
        FS_InitFile(&file);
        LocalizedFile_Open(&file, data_020c6b08);
        FS_SeekFile(&file, offset, 0);
        DC_FlushRange(data_0219a948, 0x400);
        File_Read(&file, data_0219a948, size);
        FS_CloseFile(&file);
        return (char *)data_0219a948;
    }
    return gCardData->text + gCardData->offsets[id];
}
