/* func_ov004_021fdd68: mount the settings screen's packed file system. Opens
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

extern const char data_ov004_022097d4[];
extern const char data_ov004_0220b258[];
extern const char data_ov004_0220b270[];

extern void FS_SetArchiveProc(Archive *archive, int (*proc)(void *archive, int command), u32 flags);
extern unsigned FS_LoadArchiveTables(Archive *archive, void *p, unsigned limit);
extern int FS_LoadArchive(Archive *archive, int base, int fat, int fatSize, int fnt, int fntSize, void *read, void *write);
extern int FS_RegisterArchiveName(Archive *archive, const char *name, int length);
extern void FS_InitArchive(Archive *archive);
extern int FS_ChangeDir(const char *name);

void func_ov004_021fdd68(void) {
    Region fnt;
    Region fat;
    CardFile file;
    char path[0x80];
    int base;
    unsigned size;

    data_ov004_02293a10 = func_ov004_021ff71c(sizeof(FileWork), 4);

    FS_InitFile(&file);
    if (!FS_OpenFile(&file, data_ov004_0220b258)) {
        func_02093b08();
    }
    data_ov004_02293a10->lockId = OS_GetLockID();

    base = file.top;
    FS_ReadFile(&file, &fnt, 8);
    FS_ReadFile(&file, &fat, 8);
    FS_CloseFile(&file);

    FS_InitArchive(&data_ov004_02293a10->archive);
    if (!FS_RegisterArchiveName(&data_ov004_02293a10->archive, data_ov004_022097d4, 3)) {
        func_02093b08();
    }
    FS_SetArchiveProc(&data_ov004_02293a10->archive, func_ov004_021fdc64, 0x602);
    if (!FS_LoadArchive(&data_ov004_02293a10->archive, base, fat.offset, fat.length,
                       fnt.offset, fnt.length, func_ov004_021fdc20, func_ov004_021fdc08)) {
        func_02093b08();
    }

    size = FS_LoadArchiveTables(&data_ov004_02293a10->archive, 0, 0);
    data_ov004_02293a10->tables = func_ov004_021ff740(size, 4);
    FS_LoadArchiveTables(&data_ov004_02293a10->archive, data_ov004_02293a10->tables, size);

    data_ov004_02293a10->pool = func_ov004_021fe790(0x20, data_ov004_02293a10->slots, 4);

    OS_SPrintf(path, data_ov004_0220b270, data_ov004_022097d4);
    FS_ChangeDir(path);
}
