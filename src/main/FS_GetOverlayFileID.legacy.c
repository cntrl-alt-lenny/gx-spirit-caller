/* FS_GetOverlayFileID: the archive and number of an overlay's file. */
#include <nitro/fs.h>

typedef struct {
    char pad0[0x18];
    unsigned int file;
} OverlayInfo;

extern struct FSArchive gFsRomArchive; /* the archive of the game card */

FsFileId FS_GetOverlayFileID(const OverlayInfo *info) {
    FsFileId id;

    id.archive = &gFsRomArchive;
    id.fileId = info->file;
    return id;
}
