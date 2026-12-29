#include "../game/fs_file.h"

int FS_SeekFile(void *file, int offset, int origin) {
    FsFile *stream = file;

    switch (origin) {
    case 0:
        offset += (int)stream->open.file.top;
        break;
    case 1:
        offset += stream->open.file.position;
        break;
    case 2:
        offset += (int)stream->open.file.bottom;
        break;
    default:
        return 0;
    }
    if (offset < (int)stream->open.file.top) {
        offset = (int)stream->open.file.top;
    }
    if (offset > (int)stream->open.file.bottom) {
        offset = (int)stream->open.file.bottom;
    }
    stream->open.file.position = offset;
    return 1;
}
