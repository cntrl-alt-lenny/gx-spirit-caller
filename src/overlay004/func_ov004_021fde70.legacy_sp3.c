#include "ov004_wifi.h"

extern void FS_NotifyArchiveAsyncEnd(void *self, int param2);

void func_ov004_021fde70(void *self) {
    FS_NotifyArchiveAsyncEnd(self, 0);
}
