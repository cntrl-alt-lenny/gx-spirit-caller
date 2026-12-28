#include <nitro/fs.h>
#include "../game/file_system.h"

typedef struct {
    unsigned int compressedSize : 24;
    unsigned int flags : 8;         /* bit 0: compressed */
} OverlaySizeWord;

/* The overlay information, as far as this file reads it. */
typedef struct {
    char unk00[0x4];
    void *loadAddress;
    int ramSize;
    char unk0c[0x1c - 0xc];
    OverlaySizeWord sizeWord;       /* 0x1c */
    char unk20[0x2c - 0x20];
} OverlayInfo;

extern int FS_LoadOverlayInfo(OverlayInfo *info, int processor, unsigned int id);
extern FsFileId FS_GetOverlayFileID(const OverlayInfo *info);
extern int FS_OpenFileFast(FsFile *file, FsFileId id);
extern void FS_ClearOverlayImage(OverlayInfo *info);
extern int File_Read(FsFile *file, void *dst, int length);
extern void FS_StartOverlay(OverlayInfo *info);

/* Reads overlay id from the card and starts it. Returns 1, or 0 when it could not be read. */
int Overlay_LoadAndStart(int id) {
    OverlayInfo info;
    OverlayInfo *ip = &info;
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
    if (ip->sizeWord.flags & 1) {
        size = ip->sizeWord.compressedSize;
    } else {
        size = ip->ramSize;
    }
    FS_ClearOverlayImage(ip);
    read = File_Read(&file, ip->loadAddress, size);
    FS_CloseFile(&file);
    if (read != size) {
        return 0;
    }
    FS_StartOverlay(ip);
    return 1;
}
