#include <nitro/fs.h>
#include <nitro/mi.h>
#include "../game/file_system.h"

extern int FS_OpenFileDirect(int *file, int archive, int start, int end, int a4);

/* One of the two tables: `*table` is its place in the image, `*size` its length. */
static inline void LoadTable(FsFile *file, FSArchive *archive, void **table, u32 *size,
    char *dst) {
    if (FS_OpenFileDirect((int *)file, (int)archive, (unsigned int)*table,
            (unsigned int)*table + *size, -1)) {
        if (FS_ReadFile(file, dst, *size) < 0) {
            MI_CpuFill8(dst, 0, *size);
        }
        FS_CloseFile(file);
    }
}

/* Loads both tables of an archive to memory, so that later reads of them are copies. Returns the
 * size of the buffer this needs and does nothing when `limit` is smaller. */
unsigned int FS_LoadArchiveTables(FSArchive *archive, void *tables, unsigned int limit) {
    unsigned int required;
    int size = archive->region1Size + archive->region2Size + 32;

    if ((required = ((unsigned int)size + 31) & ~31) <= limit) {
        FsFile file;
        char *dst = (char *)(((unsigned int)tables + 31) & ~31);

        FS_InitFile(&file);
        LoadTable(&file, archive, &archive->region1Ptr, &archive->region1Size, dst);
        archive->region1Ptr = dst;
        dst += archive->region1Size;
        LoadTable(&file, archive, &archive->region2Ptr, &archive->region2Size, dst);
        archive->region2Ptr = dst;
        archive->tableBuffer = tables;
        archive->callbackC = FSi_ReadMemoryCore;
        archive->flags |= FS_ARCHIVE_TABLES_IN_MEMORY;
    }
    return required;
}
