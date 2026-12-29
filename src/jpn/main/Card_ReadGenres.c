#include "../game/card_file_data.h"
#include <nitro/fs.h>
#include <nitro/os_cache.h>
#include "../game/file_system.h"

extern unsigned short Card_GetIndex(int id);

void Card_ReadGenres(int card, int *genres) {
    FsFile file;
    int offset;

    offset = Card_GetIndex(card) << 3;
    genres[1] = 0;
    genres[0] = 0;
    FS_InitFile(&file);
    FS_OpenFile(&file, gCardGenrePath);
    FS_SeekFile(&file, offset, 0);
    File_Read(&file, genres, 8);
    FS_CloseFile(&file);
    DC_StoreRange(genres, 8);
}
