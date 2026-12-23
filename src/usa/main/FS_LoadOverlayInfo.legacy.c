/* FS_LoadOverlayInfo: read the entry of overlay `id` from the overlay table of the ARM9 (processor
 * 0) or the ARM7, and look up where its file lies. The table comes from memory if data_021a8244 or
 * data_021a824c has its place there, otherwise from the card. Returns 0 on failure. */
#include <nitro/fs.h>

typedef unsigned int u32;

typedef struct {
    u32 offset, length;
} RomRegion;

typedef struct {
    void *archive;
    u32 file;
} FileId;

typedef struct {
    char entry[0x20];           /* as in the table */
    int processor;
    u32 fileTop, fileLength;
} OverlayInfo;

typedef struct {
    char pad0[0x24];
    u32 top, bottom;
    char pad2c[0x1c];
} File;

#define CARD_OVERLAYS_ARM9 ((const RomRegion *)0x027ffe50)     /* in the copy of the ROM header */
#define CARD_OVERLAYS_ARM7 ((const RomRegion *)0x027ffe58)

extern RomRegion data_021a8244;     /* the ARM9's table in memory */
extern RomRegion data_021a824c;     /* the ARM7's */
extern char data_021a8254[];        /* the archive of the game card */

extern void func_02094688(const void *src, void *dst, u32 size);
extern int FS_OpenFileFast(File *file, FileId id);
extern int FSi_LoadOverlayInfoCore(OverlayInfo *info, int processor, u32 id, void *archive, u32 arm9Offset,
                         u32 arm9Length, u32 arm7Offset, u32 arm7Length);
extern FileId FS_GetOverlayFileID(const OverlayInfo *info);

int FS_LoadOverlayInfo(OverlayInfo *info, int processor, u32 id) {
    RomRegion *table = processor == 0 ? &data_021a8244 : &data_021a824c;

    if (table->offset != 0) {
        File file;
        u32 position = id * sizeof(info->entry);

        if (position >= table->length) return 0;
        func_02094688((const void *)(table->offset + position), info, sizeof(info->entry));
        info->processor = processor;
        FS_InitFile(&file);
        if (FS_OpenFileFast(&file, FS_GetOverlayFileID(info)) == 0) return 0;
        info->fileTop = file.top;
        info->fileLength = file.bottom - file.top;
        FS_CloseFile(&file);
        return 1;
    } else {
        const RomRegion *arm9 = CARD_OVERLAYS_ARM9;
        const RomRegion *arm7 = CARD_OVERLAYS_ARM7;

        return FSi_LoadOverlayInfoCore(info, processor, id, data_021a8254, arm9->offset, arm9->length,
                             arm7->offset, arm7->length);
    }
}
