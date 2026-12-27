#include <nitro/fs.h>
#include <nitro/os_cache.h>

extern int MonsterPicture_Find(signed char *path);
extern void *Task_PostLocked(int size, int alignment, int group);
extern int File_Read(void *file, void *dst, int length);

extern char data_020c6b74[];

void *MonsterPicture_Load(signed char *path) {
    unsigned char file[0x48];
    int offset = MonsterPicture_Find(path) * 0x1024;
    void *picture;

    FS_InitFile(file);
    FS_OpenFile(file, data_020c6b74);
    picture = Task_PostLocked(0x1024, 4, 0);
    FS_SeekFile(file, offset, 0);
    File_Read(file, picture, 0x1024);
    FS_CloseFile(file);
    DC_StoreRange(picture, 0x1024);
    return picture;
}
