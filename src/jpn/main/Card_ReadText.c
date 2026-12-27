#include "../game/card_data.h"

#include <nitro/fs.h>
#include <nitro/os_cache.h>

extern char data_020c696c[];
extern char data_0219a868[];

extern int LocalizedFile_Open(void *file, void *path);
extern int File_Read(void *file, void *dst, int length);

void *Card_ReadText(int card) {
    char file[0x48];
    int index = Card_GetIndex(card);
    TextOffsets *offsets = &gCardData.cards->offsets[index];
    int start = offsets->text;
    int length = offsets[1].text - start;

    FS_InitFile(file);
    LocalizedFile_Open(file, data_020c696c);
    FS_SeekFile(file, start, 0);
    DC_FlushRange(data_0219a868, 0x400);
    File_Read(file, data_0219a868, length);
    FS_CloseFile(file);

    return data_0219a868;
}
