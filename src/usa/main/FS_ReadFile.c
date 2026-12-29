#include "../game/file_system.h"

struct FsFile;

int FS_ReadFile(void *file, void *dst, int length) {
    return FSi_ReadFileCore(file, (int)dst, length, 0);
}
