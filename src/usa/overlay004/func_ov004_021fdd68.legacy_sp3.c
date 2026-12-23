/* func_ov004_021fdd68: mount the settings screen's packed file system. Opens
 * the packed file, reads where its name and allocation tables are, registers
 * it as an archive, loads both tables into memory, builds the pool of file
 * slots and makes the new archive the current directory. */

#include "ov004_wifi.h"

typedef struct {
    int offset;
    int length;
} Region;

extern const char data_ov004_022097d4[];
extern const char data_ov004_0220b258[];
extern const char data_ov004_0220b270[];

extern int func_02090780(void);
extern void func_02097144(Archive *archive, int (*proc)(void *archive, int command), u32 flags);
extern unsigned func_02097308(Archive *archive, void *p, unsigned limit);
extern int func_020974fc(Archive *archive, int base, int fat, int fatSize, int fnt, int fntSize, void *read, void *write);
extern int func_0209760c(Archive *archive, const char *name, int length);
extern void func_0209771c(Archive *archive);
extern int func_02097cd0(const char *name);
extern int func_02097e1c(void *file, void *dst, int length);
extern int func_02097efc(CardFile *file);
extern int func_02097f44(void *file, const char *name);
extern void func_02098294(CardFile *file);

void func_ov004_021fdd68(void) {
    Region fnt;
    Region fat;
    CardFile file;
    char path[0x80];
    int base;
    unsigned size;

    data_ov004_02293a10 = func_ov004_021ff71c(sizeof(FileWork), 4);

    func_02098294(&file);
    if (!func_02097f44(&file, data_ov004_0220b258)) {
        func_02093b08();
    }
    data_ov004_02293a10->lockId = func_02090780();

    base = file.top;
    func_02097e1c(&file, &fnt, 8);
    func_02097e1c(&file, &fat, 8);
    func_02097efc(&file);

    func_0209771c(&data_ov004_02293a10->archive);
    if (!func_0209760c(&data_ov004_02293a10->archive, data_ov004_022097d4, 3)) {
        func_02093b08();
    }
    func_02097144(&data_ov004_02293a10->archive, func_ov004_021fdc64, 0x602);
    if (!func_020974fc(&data_ov004_02293a10->archive, base, fat.offset, fat.length,
                       fnt.offset, fnt.length, func_ov004_021fdc20, func_ov004_021fdc08)) {
        func_02093b08();
    }

    size = func_02097308(&data_ov004_02293a10->archive, 0, 0);
    data_ov004_02293a10->tables = func_ov004_021ff740(size, 4);
    func_02097308(&data_ov004_02293a10->archive, data_ov004_02293a10->tables, size);

    data_ov004_02293a10->pool = func_ov004_021fe790(0x20, data_ov004_02293a10->slots, 4);

    OS_SPrintf(path, data_ov004_0220b270, data_ov004_022097d4);
    func_02097cd0(path);
}
