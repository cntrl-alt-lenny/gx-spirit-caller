#include "../game/file_archives.h"
#include "../game/file_system.h"

struct FSArchive;

int FS_TryLoadTable(void *buffer, int size) {
    return FS_LoadArchiveTables(&gFsRomArchive, buffer, size);
}
