#include <nitro/fs.h>
#include <nitro/os_cache.h>

typedef struct {
    char _pad_00[0x2c];
    int *field_2c;
} card_inner_t;

typedef struct {
    card_inner_t *p0;
} card_ctx_t;

extern card_ctx_t gCardData;
extern unsigned short Card_GetIndex(int id);
extern void *Task_PostLocked(int size, int align, int flags);
extern int File_Read(void *strm, void *buf, int len);

extern char data_020c69e8[];

void *Card_LoadTexture128(int id) {
    unsigned char strm[0x48];
    int off = Card_GetIndex(id);
    int *p = gCardData.p0->field_2c + off;
    int start = p[0];
    int len = p[1] - start;
    void *buf;

    FS_InitFile(strm);
    FS_OpenFile(strm, data_020c69e8);
    buf = Task_PostLocked(len, 4, 0);
    FS_SeekFile(strm, start, 0);
    File_Read(strm, buf, len);
    FS_CloseFile(strm);
    DC_StoreRange(buf, len);
    return buf;
}
