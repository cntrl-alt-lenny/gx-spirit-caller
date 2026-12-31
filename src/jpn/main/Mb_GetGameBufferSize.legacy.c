#include "../game/download_images.h"
#include <nitro/fs.h>

#include "../game/file_system.h"
unsigned int Mb_GetGameBufferSize(FsFile *file) {
    unsigned int header[24];
    unsigned int *p = 0;
    unsigned int result = 0;
    int old;
    if (file) {
        old = file->open.file.position - file->open.file.top;
        if ((unsigned int)FS_ReadFile(file, header, 0x60) >= 0x60) {
            p = header;
        }
        FS_SeekFile(file, old, 0);
    } else {
        p = (unsigned int *)0x027ffe00;
    }
    if (p) {
        result = p[0x2c / 4] + 0x268 + p[0x3c / 4];
        if (result < 0x10000) {
            result = 0x10000;
        }
    }
    return result;
}
