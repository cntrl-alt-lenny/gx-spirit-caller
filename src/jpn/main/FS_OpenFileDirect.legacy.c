/* FS_OpenFileDirect: StyleA 97848-family -> set fields; helper(self,7) guard; f12 bits; return 1. */
#include <nitro/fs_inner.h>

int FS_OpenFileDirect(int *self, int a1, int a2, int a3, int a4) {
    self[2] = a1;
    self[14] = a4;
    self[12] = a2;
    self[13] = a3;
    if (FSi_SendCommand(self, 7) == 0) return 0;
    self[3] |= 16;
    self[3] &= ~32;
    return 1;
}
