#include <nitro/fs.h>
#include <nitro/os_cache.h>

extern int func_0202c528(int id);
extern void *Task_PostLocked(int size, int align, int flags);
extern int func_02038ad4(void *strm, void *buf, int len);

extern char data_020c6b74[];

void *func_0202c6ac(int id) {
    unsigned char strm[0x48];
    int off = func_0202c528(id) * 0x1024;
    void *buf;

    FS_InitFile(strm);
    FS_OpenFile(strm, data_020c6b74);
    buf = Task_PostLocked(0x1024, 4, 0);
    FS_SeekFile(strm, off, 0);
    func_02038ad4(strm, buf, 0x1024);
    FS_CloseFile(strm);
    DC_StoreRange(buf, 0x1024);
    return buf;
}
