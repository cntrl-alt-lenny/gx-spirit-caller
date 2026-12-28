#include "../game/file_system.h"

int Fs_OpenDirectoryByPath(void *file, const char *path) {
    FsDirPosition dir;

    if (FSi_FindPath(file, (const unsigned char *)path, 0, &dir) == 0) {
        return 0;
    }
    return Fs_OpenDirectoryByRecord(file, &dir);
}
