#include "game/card_file_data.h"
#include "game/card_text.h"
#include <nitro/fs.h>
#include <nitro/os_cache.h>

#include "game/card_data.h"
/* An open file of game/file_system.h, which cannot be included here. */
#include "game/fs_file.h"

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
    /* The original flushes only the first half of the buffer, here and below. */
    DC_FlushRange(gTextReadBuffer, sizeof(gTextReadBuffer) / 2);
    File_Read(&file, gTextReadBuffer, sizeof(TextOffsets) + sizeof(int));
    FS_CloseFile(&file);
    start = gTextReadBuffer[0];
    length = gTextReadBuffer[2] - start;
    FS_InitFile(&file);
    FS_OpenFile(&file, gCardRubyNamesPath);
    FS_SeekFile(&file, start, 0);
    DC_FlushRange(gTextReadBuffer, sizeof(gTextReadBuffer) / 2);
    File_Read(&file, gTextReadBuffer, length);
    FS_CloseFile(&file);
    return (char *)gTextReadBuffer;
}
