#include "game/card_file_data.h"
#include "game/card_text.h"
#include "game/file_io.h"
#include "game/card_data.h"

#include <nitro/fs.h>
#include <nitro/os_cache.h>

/* An open file of game/file_system.h, which cannot be included here. */
#include "game/fs_file.h"

void *Card_ReadText(int card) {
    FsFile file;
    int index = Card_GetIndex(card);
    TextOffsets *offsets = &gCardData.cards->offsets[index];
    int start = offsets->text;
    int length = offsets[1].text - start;

    FS_InitFile(&file);
    LocalizedFile_Open(&file, gCardDescPath);
    FS_SeekFile(&file, start, 0);
    DC_FlushRange(gTextReadBuffer, sizeof(gTextReadBuffer));
    File_Read(&file, gTextReadBuffer, length);
    FS_CloseFile(&file);

    return (char *)gTextReadBuffer;
}
