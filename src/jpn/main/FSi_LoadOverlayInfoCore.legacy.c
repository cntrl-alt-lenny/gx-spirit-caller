#include <nitro/fs.h>
#include "../game/file_system.h"

extern int FS_OpenFileDirect(int *file, int archive, int start, int end, int a4);
extern int FS_OpenFileFast(FsFile *file, FsFileId id);
extern FsFileId FS_GetOverlayFileID(const FsOverlayInfo *info);

/* FS_LoadOverlayInfo for a table that is still on the card. Returns 0 on failure. */
int FSi_LoadOverlayInfoCore(FsOverlayInfo *info, int processor, unsigned int id,
    FSArchive *archive, unsigned int arm9Offset, unsigned int arm9Size, unsigned int arm7Offset,
    unsigned int arm7Size) {
    FsFile file;
    unsigned int position;
    int tableOffset;
    unsigned int tableSize;

    if (processor == 0) {
        tableSize = arm9Size;
        tableOffset = arm9Offset;
    } else {
        tableSize = arm7Size;
        tableOffset = arm7Offset;
    }
    position = id * FS_OVERLAY_ENTRY_SIZE;
    if (position >= tableSize) {
        return 0;
    }
    FS_InitFile(&file);
    if (FS_OpenFileDirect((int *)&file, (int)archive, tableOffset + position,
            tableOffset + tableSize, -1) == 0) {
        return 0;
    }
    if (FS_ReadFile(&file, info, FS_OVERLAY_ENTRY_SIZE) != FS_OVERLAY_ENTRY_SIZE) {
        FS_CloseFile(&file);
        return 0;
    }
    FS_CloseFile(&file);
    info->processor = processor;
    if (FS_OpenFileFast(&file, FS_GetOverlayFileID(info)) == 0) {
        return 0;
    }
    info->fileTop = file.open.file.top;
    info->fileSize = file.open.file.bottom - file.open.file.top;
    FS_CloseFile(&file);
    return 1;
}
