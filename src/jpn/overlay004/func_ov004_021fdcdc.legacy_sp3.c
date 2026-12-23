#include "ov004_wifi.h"
#include <nitro/os_lock.h>

extern const char data_ov004_0220b250[];

extern int FS_UnloadArchiveTables(Archive *archive);
extern int FS_UnloadArchive(Archive *archive);
extern void FS_ReleaseArchiveName(Archive *archive);
extern int FS_ChangeDir(const char *name);

void func_ov004_021fdcdc(void) {
    FS_ChangeDir(data_ov004_0220b250);
    FS_UnloadArchiveTables(&data_ov004_02293a10->archive);
    FS_UnloadArchive(&data_ov004_02293a10->archive);
    FS_ReleaseArchiveName(&data_ov004_02293a10->archive);
    OS_ReleaseLockID(data_ov004_02293a10->lockId);
    data_ov004_02293a10->lockId = 0;
    func_ov004_021ff6cc((void **)data_ov004_02293a10);
    data_ov004_02293a10->tables = 0;
    func_ov004_021ff6cc(&data_ov004_02293a10);
}
