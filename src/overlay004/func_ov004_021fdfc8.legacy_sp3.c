/* func_ov004_021fdfc8: mount the settings screen's packed file system. Opens
 * the packed file, reads where its name and allocation tables are, registers
 * it as an archive, loads both tables into memory, builds the pool of file
 * slots and makes the new archive the current directory. */

typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    int offset;
    int length;
} Region;

typedef struct {
    char unk_00[0x24];
    int top;
    int bottom;
    char unk_2c[0x1c];
} File;

typedef struct {
    char unk_00[0x5c];
} Archive;

typedef struct {
    void *tables;
    void *slots[0x20];
    void *pool;
    Archive archive;
    u16 lockId;
} FileWork;

extern FileWork *data_ov004_02293c70;
extern const char data_ov004_02209a34[];
extern const char data_ov004_0220b4b8[];
extern const char data_ov004_0220b4d0[];

extern int OS_SPrintf(char *buf, const char *fmt, ...);
extern int func_02090868(void);
extern void func_02093bfc(void);
extern void func_02097238(Archive *archive, int proc, int flags);
extern unsigned func_020973fc(Archive *archive, void *p, unsigned limit);
extern int func_020975f0(Archive *archive, int base, int fat, int fatSize, int fnt, int fntSize, void *read, void *write);
extern int func_02097700(Archive *archive, int name, int length);
extern void func_02097810(Archive *archive);
extern int func_02097dc4(int name);
/* Called with three arguments: the thunk ignores its fourth parameter. */
extern int func_02097f10();
extern int func_02097ff0(File *file);
extern int func_02098038(void *file, const char *name);
extern void func_02098388(File *file);
extern int func_ov004_021fde68();
extern int func_ov004_021fde80();
extern int func_ov004_021fdec4();
extern void *func_ov004_021fe9f0(int count, void *items, int size);
extern void *func_ov004_021ff97c(u32 size, int align);
extern void *func_ov004_021ff9a0(u32 size, int align);

void func_ov004_021fdfc8(void) {
    Region fnt;
    Region fat;
    File file;
    char path[0x80];
    int base;
    unsigned size;

    data_ov004_02293c70 = func_ov004_021ff97c(sizeof(FileWork), 4);

    func_02098388(&file);
    if (!func_02098038(&file, data_ov004_0220b4b8)) {
        func_02093bfc();
    }
    data_ov004_02293c70->lockId = func_02090868();

    base = file.top;
    func_02097f10(&file, &fnt, 8);
    func_02097f10(&file, &fat, 8);
    func_02097ff0(&file);

    func_02097810(&data_ov004_02293c70->archive);
    if (!func_02097700(&data_ov004_02293c70->archive, (int)data_ov004_02209a34, 3)) {
        func_02093bfc();
    }
    func_02097238(&data_ov004_02293c70->archive, (int)func_ov004_021fdec4, 0x602);
    if (!func_020975f0(&data_ov004_02293c70->archive, base, fat.offset, fat.length,
                       fnt.offset, fnt.length, func_ov004_021fde80, func_ov004_021fde68)) {
        func_02093bfc();
    }

    size = func_020973fc(&data_ov004_02293c70->archive, 0, 0);
    data_ov004_02293c70->tables = func_ov004_021ff9a0(size, 4);
    func_020973fc(&data_ov004_02293c70->archive, data_ov004_02293c70->tables, size);

    data_ov004_02293c70->pool = func_ov004_021fe9f0(0x20, data_ov004_02293c70->slots, 4);

    OS_SPrintf(path, data_ov004_0220b4d0, data_ov004_02209a34);
    func_02097dc4((int)path);
}
