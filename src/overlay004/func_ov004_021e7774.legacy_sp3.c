typedef struct {
    unsigned char type;
    unsigned short len;
    unsigned char name[0x100];
} Entry;

typedef struct {
    unsigned short count;
    Entry entry;
    short unk106;
    short unk108;
    short unk10a;
    short unk10c;
    short unk10e;
    unsigned char unk110[0x15c];
} Work;

extern Work *data_ov004_02293b28;
extern unsigned char data_ov004_02293b24;
extern unsigned char data_ov004_022093e8[];

extern void *func_ov004_021ff97c(unsigned long size, int align);
extern void func_0209448c(int value, void *dst, int size);
extern void func_02094688(const void *src, void *dst, int n);
extern void func_02093a20(void *p);
extern void func_02093bfc(void);
extern void *func_ov004_021e7698(unsigned long size);
extern void func_ov004_021e768c(void);
extern int func_ov004_021de6f4(void *(*alloc)(unsigned long), void (*release)(void));

void func_ov004_021e7774(void) {
    Entry entry;

    data_ov004_02293b28 = func_ov004_021ff97c(0x26c, 4);
    data_ov004_02293b24 = 0;
    func_0209448c(0, &entry, sizeof(entry));
    entry.type = 0x50;
    entry.len = 0xc;
    func_02094688(data_ov004_022093e8, entry.name, 0xc);
    data_ov004_02293b28->count = 3;
    data_ov004_02293b28->entry = entry;
    data_ov004_02293b28->unk106 = 1;
    data_ov004_02293b28->unk108 = -1;
    data_ov004_02293b28->unk10a = 1;
    data_ov004_02293b28->unk10c = -1;
    data_ov004_02293b28->unk10e = -1;
    func_02093a20(data_ov004_02293b28->unk110);
    if (func_ov004_021de6f4(func_ov004_021e7698, func_ov004_021e768c) != 0) {
        func_02093bfc();
    }
}
