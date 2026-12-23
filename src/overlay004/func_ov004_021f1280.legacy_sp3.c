typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;

typedef struct {
    u32 attr01;
    u16 attr2;
} Oam;

typedef struct {
    char pad0[0x18];
    Oam *objs[5];
    Oam *objA;
    Oam *objB;
} Ctx;

extern u16 data_ov004_022095f0;
extern u16 data_ov004_022095f8;
extern u16 data_ov004_02209600;
extern u8 data_ov004_0220963c[][3];
extern Ctx *data_ov004_02293bd4;

extern int func_ov004_021f0b6c(int a);
extern void func_ov004_021fe828(int a, int b, Oam *c);

static inline void SetPosition(Oam *oam, int x, int y)
{
    oam->attr01 = (oam->attr01 & 0xfe00ff00) | (y & 0xff) | ((x & 0x1ff) << 16);
}

static inline void SetPriority(Oam *oam, int prio)
{
    oam->attr2 = (oam->attr2 & ~0xc00) | (prio << 10);
}

void func_ov004_021f1280(int a, int b, int c)
{
    u16 xs[5] = { data_ov004_022095f0, data_ov004_02209600, data_ov004_02209600,
                  data_ov004_022095f8, data_ov004_022095f8 };
    Oam **p = &data_ov004_02293bd4->objs[c];

    if (a == 1 || a == 2) {
        if (func_ov004_021f0b6c(c) == 2) {
            p = &data_ov004_02293bd4->objA;
        } else {
            p = &data_ov004_02293bd4->objB;
        }
    }
    if (data_ov004_0220963c[a][b]) {
        func_ov004_021fe828(0, data_ov004_0220963c[a][b], *p);
        SetPosition(*p, xs[a], 0);
        SetPriority(*p, 3);
    } else {
        SetPosition(*p, 0x100, 0);
    }
}
