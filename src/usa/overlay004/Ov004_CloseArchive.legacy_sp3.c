#include "ov004_wifi.h"
#include <nitro/os_lock.h>

extern const char gOv004_RomRoot[];

struct FSArchive;
extern void *FS_UnloadArchiveTables(struct FSArchive *self);
struct FSArchive;
extern int FS_UnloadArchive(struct FSArchive *archive);
struct FSArchive;
extern void FS_ReleaseArchiveName(struct FSArchive *archive);
extern int FS_ChangeDir(const char *name);

/* Unloads the program's archive and goes back to the root of the card. */
void Ov004_CloseArchive(void) {
    FS_ChangeDir(gOv004_RomRoot);
    FS_UnloadArchiveTables(&gOv004_Files->archive);
    FS_UnloadArchive(&gOv004_Files->archive);
    FS_ReleaseArchiveName(&gOv004_Files->archive);
    OS_ReleaseLockID(gOv004_Files->lockId);
    gOv004_Files->lockId = 0;
    Ov004_FreeAndClear(&gOv004_Files->tables);
    gOv004_Files->tables = 0;
    Ov004_FreeAndClear(&gOv004_Files);
}
