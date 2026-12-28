#include "../game/file_system.h"

/* Mb_ReadGameInfoFile: reads the picture or its colours to their place in an MbGameInfo. 0 if there
 * is no such file or it has another size. */
#include "../game/download_play.h"
#include <nitro/fs.h>

int Mb_ReadGameInfoFile(void *path, char *info, int isPicture) {
    MbFile file;
    int size;
    char *dst;

    size = (isPicture != 0) ? sizeof(((MbGameInfo *)0)->picture)
                            : sizeof(((MbGameInfo *)0)->colours);
    dst = info;
    if (isPicture != 0) {
        dst = (char *)((MbGameInfo *)info)->picture;
    }
    if (path == 0) {
        return 0;
    }
    FS_InitFile(&file);
    if (FS_OpenFile(&file, path) == 0) {
        return 0;
    }
    if (size != file.open.file.bottom - file.open.file.top) {
        FS_CloseFile(&file);
        return 0;
    }
    FS_ReadFile(&file, dst, size);
    FS_CloseFile(&file);
    return 1;
}
