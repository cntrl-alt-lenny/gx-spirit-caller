/* FS_LoadOverlayInfo: read the entry of overlay `id` from the overlay table of the ARM9 (processor
 * 0) or the ARM7, and look up where its file lies. The table comes from memory if gFsArm9OverlayTable or
 * gFsArm7OverlayTable has its place there, otherwise from the card. Returns 0 on failure. */
#include <nitro/fs.h>
#include "../game/file_system.h"

typedef struct {
    unsigned int offset, length;
} RomRegion;

typedef struct {
    char entry[0x20]; /* as in the table */
    int processor;
    unsigned int fileTop, fileLength;
} OverlayInfo;

#define CARD_OVERLAYS_ARM9 ((const RomRegion *)0x027ffe50)     /* in the copy of the ROM header */
#define CARD_OVERLAYS_ARM7 ((const RomRegion *)0x027ffe58)
extern RomRegion gFsArm9OverlayTable; /* the ARM9's table in memory */
extern RomRegion gFsArm7OverlayTable; /* the ARM7's */
extern char gFsRomArchive[]; /* the archive of the game card */
extern void func_02094688(const void *src, void *dst, unsigned int size);
extern int FS_OpenFileFast(FsFile *file, FsFileId id);
extern int FSi_LoadOverlayInfoCore(OverlayInfo *out, int mode, unsigned int index, void *ctx,
    unsigned int base0, unsigned int size0, unsigned int base1, unsigned int size1);
extern FsFileId FS_GetOverlayFileID(const OverlayInfo *info);

int FS_LoadOverlayInfo(OverlayInfo *info, int processor, unsigned int id) {
    RomRegion *table = processor == 0 ? &gFsArm9OverlayTable : &gFsArm7OverlayTable;

    if (table->offset != 0) {
        FsFile file;
        unsigned int position = id * sizeof(info->entry);

        if (position >= table->length) {
            return 0;
        }
        func_02094688((const void *)(table->offset + position), info, sizeof(info->entry));
        info->processor = processor;
        FS_InitFile(&file);
        if (FS_OpenFileFast(&file, FS_GetOverlayFileID(info)) == 0) {
            return 0;
        }
        info->fileTop = file.open.file.top;
        info->fileLength = file.open.file.bottom - file.open.file.top;
        FS_CloseFile(&file);
        return 1;
    } else {
        const RomRegion *arm9 = CARD_OVERLAYS_ARM9;
        const RomRegion *arm7 = CARD_OVERLAYS_ARM7;

        return FSi_LoadOverlayInfoCore(info, processor, id, gFsRomArchive, arm9->offset,
            arm9->length, arm7->offset, arm7->length);
    }
}
