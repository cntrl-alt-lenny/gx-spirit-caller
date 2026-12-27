#include <nitro/fs.h>
#include <nitro/os_cache.h>

typedef struct {
    int field_0;
    int field_4, field_8, field_c, field_10;
    char pad[4];
    int field_18;
    int field_1c;
} Obj_t;

typedef struct {
    char pad[0x24];
    int lo, hi, cur;
} obj_t;

typedef struct {
    char pad[0x2c];
    int pos;
} strm_t;

extern unsigned short Card_GetIndex(int id);
extern void *Task_PostLocked(int size, int alignment, int group);
extern int File_Read(strm_t *file, void *dst, int length);
extern char data_020c6ab4[];

void *Card_LoadTexture16(int card) {
    int stream[0x12];
    int index = Card_GetIndex(card);
    int base = index > 0 ? 0x20c : 0;
    int offset = index * 0x124;
    int size = index > 0 ? 0x124 : 0x330;
    void *texture;

    FS_InitFile((Obj_t *)stream);
    FS_OpenFile(stream, data_020c6ab4);
    texture = Task_PostLocked(size, 4, 0);
    FS_SeekFile((obj_t *)stream, offset + base, 0);
    File_Read((strm_t *)stream, texture, size);
    FS_CloseFile(stream);
    DC_StoreRange(texture, size);
    return texture;
}
