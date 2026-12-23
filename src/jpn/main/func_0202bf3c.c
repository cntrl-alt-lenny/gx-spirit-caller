#include <nitro/fs.h>
#include <nitro/os_cache.h>

typedef struct {
    char _pad_00[0x2c];
    int *field_2c;
} card_inner_t;

typedef struct {
    card_inner_t *p0;
} card_ctx_t;

extern card_ctx_t data_0219a85c;
extern unsigned short func_0202b060(int id);
extern void *Task_PostLocked(int size, int align, int flags);
extern int func_02038a84(void *strm, void *buf, int len);

extern char data_020c69e8[];

void *func_0202bf3c(int id) {
    unsigned char strm[0x48];
    int off = func_0202b060(id);
    int *p = data_0219a85c.p0->field_2c + off;
    int start = p[0];
    int len = p[1] - start;
    void *buf;

    FS_InitFile(strm);
    FS_OpenFile(strm, data_020c69e8);
    buf = Task_PostLocked(len, 4, 0);
    FS_SeekFile(strm, start, 0);
    func_02038a84(strm, buf, len);
    FS_CloseFile(strm);
    DC_StoreRange(buf, len);
    return buf;
}
