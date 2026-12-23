/* func_ov004_021fdfc8: mount the settings screen's packed file system. Opens
 * the packed file, reads where its name and allocation tables are, registers
 * it as an archive, loads both tables into memory, builds the pool of file
 * slots and makes the new archive the current directory. */

#include "ov004_wifi.h"
#include <nitro/fs.h>
#include <nitro/os_lock.h>

typedef struct {
    int offset;
    int length;
} Region;

extern const char data_ov004_02209a34[];
extern const char data_ov004_0220b4b8[];
extern const char data_ov004_0220b4d0[];

extern void FS_SetArchiveProc(Archive *archive, int (*proc)(void *archive, int command), u32 flags);
extern unsigned FS_LoadArchiveTables(Archive *archive, void *p, unsigned limit);
extern int FS_LoadArchive(Archive *archive, int base, int fat, int fatSize, int fnt, int fntSize, void *read, void *write);
extern int FS_RegisterArchiveName(Archive *archive, const char *name, int length);
extern void FS_InitArchive(Archive *archive);
extern int FS_ChangeDir(const char *name);

void func_ov004_021fdfc8(void) {
    Region fnt;
    Region fat;
    CardFile file;
    char path[0x80];
    int base;
    unsigned size;

    data_ov004_02293c70 = func_ov004_021ff97c(sizeof(FileWork), 4);

    FS_InitFile(&file);
    if (!FS_OpenFile(&file, data_ov004_0220b4b8)) {
        func_02093bfc();
    }
    data_ov004_02293c70->lockId = OS_GetLockID();

    base = file.top;
    FS_ReadFile(&file, &fnt, 8);
    FS_ReadFile(&file, &fat, 8);
    FS_CloseFile(&file);

    FS_InitArchive(&data_ov004_02293c70->archive);
    if (!FS_RegisterArchiveName(&data_ov004_02293c70->archive, data_ov004_02209a34, 3)) {
        func_02093bfc();
    }
    FS_SetArchiveProc(&data_ov004_02293c70->archive, func_ov004_021fdec4, 0x602);
    if (!FS_LoadArchive(&data_ov004_02293c70->archive, base, fat.offset, fat.length,
                       fnt.offset, fnt.length, func_ov004_021fde80, func_ov004_021fde68)) {
        func_02093bfc();
    }

    size = FS_LoadArchiveTables(&data_ov004_02293c70->archive, 0, 0);
    data_ov004_02293c70->tables = func_ov004_021ff9a0(size, 4);
    FS_LoadArchiveTables(&data_ov004_02293c70->archive, data_ov004_02293c70->tables, size);

    data_ov004_02293c70->pool = func_ov004_021fe9f0(0x20, data_ov004_02293c70->slots, 4);

    OS_SPrintf(path, data_ov004_0220b4d0, data_ov004_02209a34);
    FS_ChangeDir(path);
}
