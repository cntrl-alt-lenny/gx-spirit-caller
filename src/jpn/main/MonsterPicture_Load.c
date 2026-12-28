#include <nitro/fs.h>
#include <nitro/os_cache.h>
#include "../game/file_system.h"

extern int MonsterPicture_Find(signed char *path);
extern void *Task_PostLocked(int size, int alignment, int group);
extern int File_Read(FsFile *file, void *dst, int length);

extern char gMiniMonsterImagePath[];

void *MonsterPicture_Load(signed char *path) {
    FsFile file;
    int offset = MonsterPicture_Find(path) * 0x1024;
    void *picture;

    FS_InitFile(&file);
    FS_OpenFile(&file, gMiniMonsterImagePath);
    picture = Task_PostLocked(0x1024, 4, 0);
    FS_SeekFile(&file, offset, 0);
    File_Read(&file, picture, 0x1024);
    FS_CloseFile(&file);
    DC_StoreRange(picture, 0x1024);
    return picture;
}
