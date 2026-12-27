/* An open file: FS_InitFile clears it, and lo, hi and cur are its first,
 * last and current position on the card. */
#include "../game/memory.h"
#include <nitro/fs.h>
#include <nitro/os_cache.h>

typedef struct { int state[8]; char pad20[4]; int lo, hi, cur; char pad30[0x18]; } File;
extern unsigned short Card_GetIndex(int id);
extern int File_Read(File *file, void *dst, int length);
extern char data_020c69c0[]; /* "card/CARD_5bg26.bin" */
extern unsigned char data_02105dd8[];

#define SMALL_PICTURE_SIZE 0x434
#define FIRST_PICTURE_SIZE 0x640

void *Card_LoadSmallPicture(int id) {
    File file;
    int offset;
    int index = Card_GetIndex(id);
    int size;
    int base;
    void *picture;

    if (index > 0) {
        base = FIRST_PICTURE_SIZE - SMALL_PICTURE_SIZE;
    } else {
        base = 0;
    }
    offset = index * SMALL_PICTURE_SIZE;
    size = index > 0 ? SMALL_PICTURE_SIZE : FIRST_PICTURE_SIZE;
    FS_InitFile(&file);
    FS_OpenFile(&file, data_020c69c0);
    picture = Task_PostLocked(size, 4, 0);
    FS_SeekFile(&file, offset + base, 0);
    File_Read(&file, picture, size);
    FS_CloseFile(&file);
    DC_StoreRange(picture, size);
    data_02105dd8[index] |= 2;
    return picture;
}
