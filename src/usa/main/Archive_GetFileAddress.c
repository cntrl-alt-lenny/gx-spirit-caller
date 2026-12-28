#include "../game/file_system.h"

void *Archive_GetFileAddress(const char *path) {
    /* The original reserves one extra word after the file on the stack. */
    struct {
        FsFile file;
        unsigned int pad48;
    } local;
    void *result = 0;

    FS_InitFile(&local.file);
    if (FS_OpenFile(&local.file, path) != 0) {
        MountedArchive *archive = (MountedArchive *)local.file.archive;

        result = archive->image + local.file.open.file.top;
        FS_CloseFile(&local.file);
    }
    return result;
}
