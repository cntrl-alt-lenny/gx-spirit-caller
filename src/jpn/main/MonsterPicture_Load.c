#include <nitro/fs.h>
#include <nitro/os_cache.h>

extern int MonsterPicture_Find(int id);
extern void *Task_PostLocked(int size, int align, int flags);
extern int File_Read(void *strm, void *buf, int len);

extern char data_020c6a94[];

void *MonsterPicture_Load(int id) {
    unsigned char strm[0x48];
    int off = MonsterPicture_Find(id) * 0x1024;
    void *buf;

    FS_InitFile(strm);
    FS_OpenFile(strm, data_020c6a94);
    buf = Task_PostLocked(0x1024, 4, 0);
    FS_SeekFile(strm, off, 0);
    File_Read(strm, buf, 0x1024);
    FS_CloseFile(strm);
    DC_StoreRange(buf, 0x1024);
    return buf;
}
