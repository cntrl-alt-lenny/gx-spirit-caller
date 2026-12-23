typedef unsigned short u16;

typedef struct {
    char unk_0[0x40];
    int state;
    char unk_44[0x18];
    u16 aid;
    char unk_5e[2];
    u16 bitmap;
} Work;

extern Work *data_ov004_02293c68;
extern void (*data_ov004_02293c64)(int level, const char *format, int value);
extern char data_ov004_0220b3a0[];

extern void func_02093bfc(void);
extern short func_ov004_021fbeac(u16 bitmap);
extern void func_ov004_021fcc30(int state);

u16 func_ov004_021fbfa4(void) {
    if (data_ov004_02293c68->state != 7) {
        func_02093bfc();
    }
    func_ov004_021fcc30(1);
    data_ov004_02293c68->aid = func_ov004_021fbeac(data_ov004_02293c68->bitmap);
    if (data_ov004_02293c64 != 0) {
        data_ov004_02293c64(0x8000000, data_ov004_0220b3a0, data_ov004_02293c68->aid);
    }
    return data_ov004_02293c68->aid;
}
