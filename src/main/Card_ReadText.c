#include <nitro/fs.h>
#include <nitro/os_cache.h>

typedef struct {
    int unused;
    int frame;
} Record_0219a93c;

typedef struct {
    char _pad_00[0x8];
    Record_0219a93c *table;
} P0_0219a93c;

typedef struct {
    P0_0219a93c *p0;
} Struct0219a93c;

extern Struct0219a93c gCardData;
extern char data_020c6a4c[];
extern char data_0219a948[];

extern unsigned short Card_GetIndex(int id);
extern int LocalizedFile_Open(void *obj, void *a1);
extern int File_Read(void *a, void *b, int c);

void *Card_ReadText(int cardId) {
    char localbuf[0x48];
    int id = Card_GetIndex(cardId);
    Record_0219a93c *rec = &gCardData.p0->table[id];
    int start = rec->frame;
    int duration = rec[1].frame - start;

    FS_InitFile(localbuf);
    LocalizedFile_Open(localbuf, data_020c6a4c);
    FS_SeekFile(localbuf, start, 0);
    DC_FlushRange(data_0219a948, 0x400);
    File_Read(localbuf, data_0219a948, duration);
    FS_CloseFile(localbuf);

    return data_0219a948;
}
