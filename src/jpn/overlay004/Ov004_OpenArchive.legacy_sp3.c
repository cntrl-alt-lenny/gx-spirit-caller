#include "ov004_wifi.h"
#include <nitro/fs.h>
#include <nitro/os_lock.h>

/* A part of the archive. */
typedef struct {
    int offset;
    int length;
} Region;

extern const char gOv004_ArchiveName[];
extern char gOv004_ArchivePath[];
extern char gOv004_ArchiveRootFormat[];

typedef int FsArchiveProc(struct FsFile *file, int command);
extern void FS_SetArchiveProc(struct FSArchive *archive, FsArchiveProc *proc,
        u32 modeBits);
extern u32 FS_LoadArchiveTables(struct FSArchive *archive, void *tables, u32 limit);
extern int FS_LoadArchive(struct FSArchive *archive, unsigned int image, unsigned int fatOffset,
        unsigned int fatSize, unsigned int nameOffset, unsigned int nameSize, void *readFunc,
        void *writeFunc);
extern int FS_RegisterArchiveName(struct FSArchive *archive, const char *name, int length);
extern void FS_InitArchive(struct FSArchive *archive);
extern int FS_ChangeDir(const char *name);

/* Mounts "rom:/dwc/utility.bin" as the archive "dwc" and makes it the current directory. The file
 * starts with the places of its two tables. */
void Ov004_OpenArchive(void) {
    Region fnt;
    Region fat;
    CardFile file;
    char path[128];
    int base;
    u32 size;

    gOv004_Files = Ov004_AllocCleared(sizeof(FileWork), 4);

    FS_InitFile(&file);
    if (!FS_OpenFile(&file, gOv004_ArchivePath)) {
        OS_HaltForever();
    }
    gOv004_Files->lockId = OS_GetLockID();

    base = file.top;
    FS_ReadFile(&file, &fnt, sizeof(fnt));
    FS_ReadFile(&file, &fat, sizeof(fat));
    FS_CloseFile(&file);

    FS_InitArchive(&gOv004_Files->archive);
    if (!FS_RegisterArchiveName(&gOv004_Files->archive, gOv004_ArchiveName, 3)) {
        OS_HaltForever();
    }
    FS_SetArchiveProc(&gOv004_Files->archive, Ov004_HandleArchiveCommand, 0x602);
    if (!FS_LoadArchive(&gOv004_Files->archive, base, fat.offset, fat.length, fnt.offset,
                        fnt.length, Ov004_ReadArchive, Ov004_FailArchiveWrite)) {
        OS_HaltForever();
    }

    size = FS_LoadArchiveTables(&gOv004_Files->archive, 0, 0);
    gOv004_Files->tables = Ov004_AllocMemory(size, 4);
    FS_LoadArchiveTables(&gOv004_Files->archive, gOv004_Files->tables, size);

    gOv004_Files->pool = Ov004_CreateFilledPool(32, gOv004_Files->slots, sizeof(void *));

    OS_SPrintf(path, gOv004_ArchiveRootFormat, gOv004_ArchiveName);
    FS_ChangeDir(path);
}
