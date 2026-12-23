typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    char name[25];
} PalettePath;

typedef struct {
    char name[22];
} MapPath;

typedef struct {
    void *networks;
    void *palette;
    void *map;
} NetworkList;

extern const MapPath data_ov004_022094bc;
extern const PalettePath data_ov004_022094d4;
extern const char data_ov004_0220ac34[];
extern NetworkList *data_ov004_02293bb4;
extern void func_0208fa58(void *a, int b, u32 c);
extern void func_ov004_021e3b10(const char *, void (*)(void *, int, u32));
extern char *func_ov004_021e3b58(const char *);
extern void func_ov004_021f726c(void);
extern void func_ov004_021f72b4(void *);
extern void *func_ov004_021fdd74(const char *, u32 *, int);

void func_ov004_021ede14(void) {
    PalettePath palette = data_ov004_022094d4;
    MapPath map = data_ov004_022094bc;

    func_ov004_021e3b10(data_ov004_0220ac34, func_0208fa58);
    data_ov004_02293bb4->palette = func_ov004_021fdd74(func_ov004_021e3b58(palette.name), 0, 4);
    func_ov004_021f72b4(data_ov004_02293bb4->palette);
    func_ov004_021f726c();
    data_ov004_02293bb4->map = func_ov004_021fdd74(func_ov004_021e3b58(map.name), 0, 4);

    *(u16 *)0x04001008 = (*(u16 *)0x04001008 & ~3) | 3;
    *(u16 *)0x0400100a = (*(u16 *)0x0400100a & ~3) | 3;
    *(u16 *)0x04000008 = (*(u16 *)0x04000008 & ~3) | 3;
    *(u16 *)0x0400000a = (*(u16 *)0x0400000a & ~3) | 2;
    *(u16 *)0x0400000c = (*(u16 *)0x0400000c & ~3) | 3;
    *(u16 *)0x0400000e = (*(u16 *)0x0400000e & ~3) | 2;
}
