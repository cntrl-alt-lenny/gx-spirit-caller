typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    char name[22];
} PalettePath;

typedef struct {
    char name[23];
} MapPath;

typedef struct {
    unsigned long long a;
    unsigned long long b;
    unsigned short info;
    char tail[2];
} Record;

typedef struct {
    u16 colours[16];
} Palette;

extern const PalettePath data_ov004_02209448;
extern const MapPath data_ov004_02209460;
extern const char data_ov004_0220ab34[];
extern const char data_ov004_0220ab4c[];
extern void *data_ov004_02293b74;
extern void func_02044610(Record *rec);
extern void func_0208f7e8(void *a, int b, u32 c);
extern void func_0208fb28(void *a, int b, u32 c);
extern void func_0208ffec(void *src, int off, unsigned int n);
extern void func_02092904(void *, u32);
extern void func_02094688(const void *src, void *dst, int n);
extern void func_ov004_021e3b10(const char *, void (*)(void *, int, u32));
extern char *func_ov004_021e3b58(const char *);
extern void func_ov004_021fdd38(void *);
extern void *func_ov004_021fdd74(const char *, u32 *, int);

void func_ov004_021ea1a8(void) {
    PalettePath palette = data_ov004_02209448;
    MapPath map = data_ov004_02209460;
    Record rec;
    Palette *src;
    Palette *dst;
    int i;
    Palette *palettes;

    func_ov004_021e3b10(data_ov004_0220ab34, func_0208f7e8);
    func_ov004_021e3b10(data_ov004_0220ab4c, func_0208fb28);
    data_ov004_02293b74 = func_ov004_021fdd74(func_ov004_021e3b58(map.name), 0, 4);
    palettes = func_ov004_021fdd74(func_ov004_021e3b58(palette.name), 0, 4);
    func_02044610(&rec);
    if (rec.a == 0) {
        src = &palettes[6];
        dst = &palettes[2];
        for (i = 0; i < 2; i++) {
            func_02094688(src, dst, sizeof(Palette));
            src++;
            dst++;
        }
    }
    func_02092904(palettes, 0x200);
    func_0208ffec(palettes, 0, 0x200);
    func_ov004_021fdd38(palettes);

    *(u16 *)0x04001008 = (*(u16 *)0x04001008 & ~3) | 3;
    *(u16 *)0x0400100a = (*(u16 *)0x0400100a & ~3) | 3;
    *(u16 *)0x0400000a = (*(u16 *)0x0400000a & ~3) | 3;
    *(u16 *)0x0400000c = (*(u16 *)0x0400000c & ~3) | 3;
}
