typedef unsigned short u16;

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
extern const char data_ov004_0220b4b0[];

extern void func_020908c0(u16 lockId);
extern int func_02097364(Archive *archive);
extern int func_02097528(Archive *archive);
extern void func_02097668(Archive *archive);
extern int func_02097dc4(int name);
extern void func_ov004_021ff92c(void **block);

void func_ov004_021fdf3c(void) {
    func_02097dc4((int)data_ov004_0220b4b0);
    func_02097364(&data_ov004_02293c70->archive);
    func_02097528(&data_ov004_02293c70->archive);
    func_02097668(&data_ov004_02293c70->archive);
    func_020908c0(data_ov004_02293c70->lockId);
    data_ov004_02293c70->lockId = 0;
    func_ov004_021ff92c((void **)data_ov004_02293c70);
    data_ov004_02293c70->tables = 0;
    func_ov004_021ff92c((void **)&data_ov004_02293c70);
}
