#include <nitro/fs_inner.h>

int FS_CloseFile(int *file) {
    if (FSi_SendCommand(file, 8) == 0) {
        return 0;
    }
    file[2] = 0;
    file[4] = 14;
    file[3] &= ~0x30;
    return 1;
}
