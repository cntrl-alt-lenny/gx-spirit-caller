#include <nitro/os_irq.h>
#include "../game/file_system.h"

extern FsDirPosition gFsCurrentDir;

extern FSArchive *gFsArchiveList;

void FS_ReleaseArchiveName(FSArchive *archive) {
    int saved;
    if (archive->name == 0) {
        return;
    }
    saved = OS_DisableIrq();
    if (archive->next != 0) {
        archive->next->prev = archive->prev;
    }
    if (archive->prev != 0) {
        archive->prev->next = archive->next;
    }
    archive->name = 0;
    archive->prev = 0;
    archive->next = archive->prev;
    archive->flags = archive->flags & ~1;
    if (gFsCurrentDir.archive == archive) {
        gFsCurrentDir.position = 0;
        gFsCurrentDir.fileId = 0;
        gFsCurrentDir.archive = gFsArchiveList;
        gFsCurrentDir.dirId = 0;
    }
    OS_RestoreIrq(saved);
}
