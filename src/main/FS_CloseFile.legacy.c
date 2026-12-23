/* FS_CloseFile: StyleA 97848-family -> helper(self,8) guard; set fields; return 1. */
#include <nitro/fs_inner.h>

int FS_CloseFile(int *self) {
    if (FSi_SendCommand(self, 8) == 0) return 0;
    self[2] = 0;
    self[4] = 14;
    self[3] &= ~0x30;
    return 1;
}
