#include "game/file_system.h"

/* Mb_ReadGameBlock: on the loading thread, reads a block of the cache from the archive. After a
 * failure the block starts at 0 and may be replaced. */
#include "game/download_play.h"
#include <nitro/fs.h>

typedef struct FSArchive Archive;

extern struct FSArchive *FS_FindArchive(const char *name, int length);
extern int FS_OpenFileDirect(FsFile *file, FSArchive *archive, int start, int end, int);

int Mb_ReadGameBlock(MbTask *task) {
    MbCacheBlock *block = task->block;
    MbCache *cache = task->cache;
    MbFile file;
    Archive *archive;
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
    if (state != MB_CACHE_REPLACEABLE) {
        block->start = 0;
        state = MB_CACHE_REPLACEABLE;
        block->state = state;
    }
    return state;
}
