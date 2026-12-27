#include <nitro/fs.h>
#include <nitro/os_cache.h>

#include "game/card_data.h"
extern char data_020c6a24[];
extern char data_020c6a38[];
extern int data_0219a948[];
extern int File_Read(char *file, void *dst, int length);

/* Only Japanese has a separate file for names with readings. */
char *Card_GetRubyName(int id) {
    char file[0x48];
    int offset;
    int start;
    int length;

    if (gCardData.cards->language != 0) {
        return Card_GetName(id);
    }
    offset = Card_GetIndex(id) * sizeof(TextOffsets);
    FS_InitFile(file);
    FS_OpenFile(file, data_020c6a24);
    FS_SeekFile(file, offset, 0);
    DC_FlushRange(data_0219a948, 0x200);
    File_Read(file, data_0219a948, 12);
    FS_CloseFile(file);
    start = data_0219a948[0];
    length = data_0219a948[2] - start;
    FS_InitFile(file);
    FS_OpenFile(file, data_020c6a38);
    FS_SeekFile(file, start, 0);
    DC_FlushRange(data_0219a948, 0x200);
    File_Read(file, data_0219a948, length);
    FS_CloseFile(file);
    return (char *)data_0219a948;
}
