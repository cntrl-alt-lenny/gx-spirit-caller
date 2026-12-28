#include <nitro/fs.h>
#include <nitro/mi.h>
#include "../game/file_system.h"

extern int FS_OpenFileDirect(FsFile *file, FSArchive *archive, int start, int end, int a4);

/* One of the two tables: `*table` is its place in the image, `*size` its length. */
static inline void LoadTable(FsFile *file, FSArchive *archive, void **table, u32 *size,
    char *dst) {
    if (FS_OpenFileDirect(file, archive, (unsigned int)*table,
            (unsigned int)*table + *size, -1)) {
        if (FS_ReadFile(file, dst, *size) < 0) {
            MI_CpuFill8(dst, 0, *size);
        }
        FS_CloseFile(file);
    }
}

/* Return the required buffer size. Load both tables only when the buffer is large enough. */
unsigned int FS_LoadArchiveTables(FSArchive *archive, void *tables, unsigned int limit) {
    unsigned int required;
    int size = archive->region1Size + archive->region2Size + 32;

    required = ((unsigned int)size + 31) & ~31;
    if (required <= limit) {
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
