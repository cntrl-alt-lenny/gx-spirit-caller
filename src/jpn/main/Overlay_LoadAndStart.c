#include <nitro/fs.h>
#include "../game/file_system.h"

extern int FS_LoadOverlayInfo(FsOverlayInfo *info, int processor, unsigned int id);
extern FsFileId FS_GetOverlayFileID(const FsOverlayInfo *info);
extern int FS_OpenFileFast(FsFile *file, FsFileId id);
extern void FS_ClearOverlayImage(FsOverlayInfo *info);
extern int File_Read(FsFile *file, void *dst, int length);
extern void FS_StartOverlay(FsOverlayInfo *info);

/* Reads overlay id from the card and starts it. Returns 1, or 0 when it could not be read. */
int Overlay_LoadAndStart(int id) {
    FsOverlayInfo info;
    FsOverlayInfo *ip = &info;
    FsFile file;
    int size;
    int read;

    if (!FS_LoadOverlayInfo(ip, 0, id)) {
        return 0;
    }
    FS_InitFile(&file);
    if (!FS_OpenFileFast(&file, FS_GetOverlayFileID(ip))) {
        return 0;
    }
    if (ip->flags & 1) {
        size = ip->packedSize;
    } else {
        size = ip->ramSize;
    }
    FS_ClearOverlayImage(ip);
    read = File_Read(&file, ip->ramStart, size);
    FS_CloseFile(&file);
    if (read != size) {
        return 0;
    }
    FS_StartOverlay(ip);
    return 1;
}
