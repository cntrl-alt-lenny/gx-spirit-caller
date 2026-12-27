#include <nitro/fs.h>
#include <nitro/os_cache.h>

extern char data_020c6980[];
extern int  Card_GetIndex(int id);
extern int File_Read(void *file, void *dst, int length);

void Card_ReadGenres(int card, int *genres) {
    unsigned char file[0x48];
    int offset;

    offset = Card_GetIndex(card) << 3;
    genres[1] = 0;
    genres[0] = 0;
    FS_InitFile(file);
    FS_OpenFile(file, data_020c6980);
    FS_SeekFile(file, offset, 0);
    File_Read(file, genres, 8);
    FS_CloseFile(file);
    DC_StoreRange(genres, 8);
}
