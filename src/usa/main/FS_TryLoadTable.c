#include "../game/file_system.h"

struct FSArchive;
extern struct FSArchive gFsRomArchive;

int FS_TryLoadTable(void *buffer, int size) {
    return FS_LoadArchiveTables(&gFsRomArchive, buffer, size);
}
