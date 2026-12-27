#include <nitro/fs_inner.h>

int FS_OpenFileDirect(int *file, int archive, int start, int end, int a4) {
    file[2] = archive;
    file[14] = a4;
    file[12] = start;
    file[13] = end;
    if (FSi_SendCommand(file, 7) == 0) {
        return 0;
    }
    file[3] |= 16;
    file[3] &= ~32;
    return 1;
}
