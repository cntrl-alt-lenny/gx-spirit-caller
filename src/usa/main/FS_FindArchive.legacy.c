#include <nitro/os_irq.h>
#include "../game/file_system.h"

extern unsigned int FSi_GetPackedName(const char *name, int length);
extern FSArchive *gFsArchiveList;

FSArchive *FS_FindArchive(const char *name, int length) {
    int key = FSi_GetPackedName(name, length);
    int irqState = OS_DisableIrq();
    FSArchive *archive = gFsArchiveList;
    while (archive != 0 && (int)archive->name != key) {
        archive = archive->next;
    }
    OS_RestoreIrq(irqState);
    return archive;
}
