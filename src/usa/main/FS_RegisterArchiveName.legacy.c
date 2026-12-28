/* FS_RegisterArchiveName: adds the archive at the end of gFsArchiveList unless the name is taken.
 * The first archive also becomes the current directory. */

#include <nitro/os_irq.h>
#include "../game/file_system.h"

extern FSArchive *gFsArchiveList;
extern FsDirPosition gFsCurrentDir;
extern FSArchive *FS_FindArchive(const char *name, int length);
extern unsigned int FSi_GetPackedName(const char *name, int length);

int FS_RegisterArchiveName(FSArchive *archive, const char *name, int length) {
    int result = 0;
    int saved = OS_DisableIrq();
    if (FS_FindArchive(name, length) == 0) {
        FSArchive *head = gFsArchiveList;
        if (head == 0) {
            gFsArchiveList = archive;
            gFsCurrentDir.archive = archive;
            gFsCurrentDir.position = 0;
            gFsCurrentDir.fileId = 0;
            gFsCurrentDir.dirId = 0;
        } else {
            FSArchive *cur = head;
            FSArchive *next = head->next;
            if (next != 0) {
                do {
                    cur = next;
                    next = cur->next;
                } while (next != 0);
            }
            cur->next = archive;
            archive->prev = cur;
        }
        archive->name = FSi_GetPackedName(name, length);
        result = 1;
        archive->flags = archive->flags | 1;
    }
    OS_RestoreIrq(saved);
    return result;
}
