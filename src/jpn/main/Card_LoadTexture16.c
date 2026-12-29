#include <nitro/fs.h>
#include <nitro/os_cache.h>
#include "../game/file_system.h"

/* card/CARD_5tx16.bin: one record for each card, in card index order. The first is longer. */
#define RECORD_SIZE 0x124
#define FIRST_RECORD_SIZE 0x330

extern unsigned short Card_GetIndex(int id);
extern void *Memory_AllocForGroup(int size, int alignment, int group);
extern int File_Read(FsFile *file, void *dst, int length);
extern char gCardTexture16Path[];            /* "card/CARD_5tx16.bin" */

/* Loads the record of a card into a new block. */
void *Card_LoadTexture16(int card) {
    FsFile file;
    int index = Card_GetIndex(card);
    int extra = index > 0 ? FIRST_RECORD_SIZE - RECORD_SIZE : 0;
    int offset = index * RECORD_SIZE;
    int size = index > 0 ? RECORD_SIZE : FIRST_RECORD_SIZE;
    void *record;

    FS_InitFile(&file);
    FS_OpenFile(&file, gCardTexture16Path);
    record = Memory_AllocForGroup(size, 4, 0);
    FS_SeekFile(&file, offset + extra, 0);
    File_Read(&file, record, size);
    FS_CloseFile(&file);
    DC_StoreRange(record, size);
    return record;
}
