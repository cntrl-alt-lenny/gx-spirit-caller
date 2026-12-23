typedef unsigned int u32;
typedef unsigned short u16;
typedef struct {
    void *resource;
    u32 unk4, unk8, unkc;
    short unk10, unk12;
    u16 f14:4, flag14:1, rest14:11;
    u16 f16;
    u32 unk18, unk1c, unk20, unk24;
} Obj;
typedef struct { int scale; int mode; int unused[2]; void *entry; } Record;
typedef struct { u32 attr; u16 tile; } Sprite;
typedef struct {
    char pad0[0x74];
    int f74;
    char pad78[0x8c - 0x78];
    int f8c;
    int f90;
    int f94;
    char pad98[0xa4 - 0x98];
    int fa4;
    char pada8[0xb0 - 0xa8];
    int fb0;
    char padb4[0x5258 - 0xb4];
    char f5258[0x5f90 - 0x5258];
    Record f5f90;
} State;
typedef struct {
    char pad0[0xba8];
    int fba8;
    char padbac[0xbcd - 0xbac];
    signed char fbcd;
} G40ac;
typedef struct { u32 first; u32 mode:3; u32 rest:29; } G4f4c;

extern State data_ov004_0220b500;
extern G40ac data_021040ac;
extern G4f4c data_02104f4c;
extern char data_02104c94[];
extern char data_ov004_02209cc8[];
extern int func_0208e0a0(void);
extern void func_02094550(void *src, void *dst, u32 count);
extern void func_02001d68(int arg);
extern void func_ov004_021cb63c(int index, int text, int width);
extern int OS_SPrintf(char *, const char *, ...);
extern void *func_02006c0c(void *path, int align, int flags);
extern int func_0201d47c(Obj *o);
extern int func_0201e5b8(Obj *o);
extern void Task_Invoke(void *p);
extern char *func_0202c0c0(int id);
extern Sprite *func_02005dac(int kind, int slot);
extern void func_ov004_021cb778(int x, int y, int tile, int pal, int width);
extern void func_ov004_021ca0a4(Record *self, int a, int x, int y, void *p, int index);
extern void func_ov004_021cb568(int x, int y, int w, int h);
extern void func_02094504(int value, void *dest, int size);

void func_ov004_021cd3b4(void) {
    State *s = &data_ov004_0220b500;
    char name[32];
    Obj o;
    Sprite sprite;
    void *resource;
    int i;

    if (s->f8c <= 0x100) return;

    if (s->f74 != 0) {
        if (s->f94 == 0) {
            func_02094550(s->f5258, (char *)func_0208e0a0() + 0x200, 0x280);
            func_02001d68(data_021040ac.fbcd);
            func_ov004_021cb63c(2, (int)data_02104c94, 0x80);
            OS_SPrintf(name, data_ov004_02209cc8, (((data_021040ac.fba8 & 0x3e0) >> 5) - 1) * 10 + (data_021040ac.fba8 & 0x1f));
            resource = func_02006c0c(name, 4, 0);
            func_0201d47c(&o);
            o.resource = resource;
            o.f14 = 9;
            o.unkc = 0x4080;
            o.flag14 = 1;
            o.unk10 = -1;
            func_0201e5b8(&o);
            Task_Invoke(resource);
            func_02001d68(data_02104f4c.mode);
            for (i = 0; i < 2; i++) {
                func_ov004_021cb63c(i + 3, (int)func_0202c0c0(i + 0x3bb), 0x80);
            }
        }
        sprite.attr = ((u32)((s->f8c + 0x17) & 0x1ff) << 16) | (((0x81 - s->fa4) & 0xff) | 0x2000 | 0xc0000000);
        sprite.tile = 0x2881;
        *func_02005dac(2, 0) = sprite;
        func_ov004_021cb778(0x4e, 0x81 - s->fa4, 2, 2, 0x80);
        func_ov004_021ca0a4(&s->f5f90, 2, 9, 0x63 - s->fa4, (void *)3, (s->fb0 == 1 ? 1 : 0) + 0xf);
        func_ov004_021ca0a4(&s->f5f90, 2, 0x75, 0x63 - s->fa4, (void *)3, (s->fb0 == 2 ? 1 : 0) + 0xf);
        func_ov004_021cb778(-4, 0x68 - s->fa4, 3, 3, 0x80);
        func_ov004_021cb778(0x68, 0x68 - s->fa4, 4, 3, 0x80);
        if (s->f90 == 0) {
            func_ov004_021cb568(9, 0x63 - s->fa4, 0x67, 0x18);
        } else if (s->f90 == 1) {
            func_ov004_021cb568(0x75, 0x63 - s->fa4, 0x67, 0x18);
        }
        if (s->f94 < 5) s->f94++;
    } else if (s->f94 > 0) {
        if (--s->f94 == 0) {
            func_02094504(0, (char *)func_0208e0a0() + 0x200, 0x280);
        }
    }
    s->fa4 = 0;
}
