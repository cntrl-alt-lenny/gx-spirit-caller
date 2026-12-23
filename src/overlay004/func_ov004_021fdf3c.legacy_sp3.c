#include "ov004_wifi.h"
#include <nitro/os_lock.h>

extern const char data_ov004_0220b4b0[];

extern int FS_UnloadArchiveTables(Archive *archive);
extern int FS_UnloadArchive(Archive *archive);
extern void FS_ReleaseArchiveName(Archive *archive);
extern int FS_ChangeDir(const char *name);

void func_ov004_021fdf3c(void) {
    FS_ChangeDir(data_ov004_0220b4b0);
    FS_UnloadArchiveTables(&data_ov004_02293c70->archive);
    FS_UnloadArchive(&data_ov004_02293c70->archive);
    FS_ReleaseArchiveName(&data_ov004_02293c70->archive);
    OS_ReleaseLockID(data_ov004_02293c70->lockId);
    data_ov004_02293c70->lockId = 0;
    func_ov004_021ff92c((void **)data_ov004_02293c70);
    data_ov004_02293c70->tables = 0;
    func_ov004_021ff92c(&data_ov004_02293c70);
}
