#include <nitro/fs.h>
#include <nitro/os_cache.h>

extern int func_0202c4d4(int id);
extern void *Task_PostLocked(int size, int align, int flags);
extern int func_02038a84(void *strm, void *buf, int len);

extern char data_020c6a94[];

void *func_0202c658(int id) {
    unsigned char strm[0x48];
    int off = func_0202c4d4(id) * 0x1024;
    void *buf;

    FS_InitFile(strm);
    FS_OpenFile(strm, data_020c6a94);
    buf = Task_PostLocked(0x1024, 4, 0);
    FS_SeekFile(strm, off, 0);
    func_02038a84(strm, buf, 0x1024);
    FS_CloseFile(strm);
    DC_StoreRange(buf, 0x1024);
    return buf;
}
