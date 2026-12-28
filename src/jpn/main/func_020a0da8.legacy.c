/* Mb_ReadGameBlock: on the loading thread, reads a block of the cache from the archive. Halts if the block is not
 * ready after the read. */
#include "../game/file_system.h"
#include "../game/download_play.h"
#include <nitro/fs.h>

extern void OS_HaltForever(void);

extern FSArchive *FS_FindArchive(const char *name, int length);
extern int FS_OpenFileDirect(FsFile *file, FSArchive *archive, int start, int end, int);

int Mb_ReadGameBlock(MbTask *task) {
    MbCacheBlock *block = task->block;
    MbCache *cache = task->cache;
    MbFile file;
    FSArchive *archive;
    int state;
    int start;

    FS_InitFile(&file);
    start = block->start;
    archive = FS_FindArchive(cache->archiveName, cache->archiveNameLength);
    if (FS_OpenFileDirect(&file, archive, start, start + block->size, -1) != 0) {
        if (FS_ReadFile(&file, block->data, block->size) == block->size) {
            block->state = MB_CACHE_REPLACEABLE;
        }
        FS_CloseFile(&file);
    }
    state = block->state;
    if (state == MB_CACHE_REPLACEABLE) {
        return state;
    }
    OS_HaltForever();
}
