extern char data_021040ac[];
extern char data_02104f4c[];
extern unsigned short data_0210599e, data_021059a4;
extern int data_021059a0, data_021059a8;
extern char data_021059cc[], data_021059d0[];
extern unsigned short data_ov002_022cc822[][4];
typedef unsigned short u16;
typedef struct { u16 from, to, current; } Area;
typedef struct { int index; Area slots, extra; u16 id; int active; } State;
typedef struct { u16 x, y, z, pad; } Entry;
extern State data_ov002_022d0f98;
extern unsigned int func_020117ac(int i);
extern int func_02034784(void);
extern int func_020b3870(int numerator, int denominator);
extern int func_0207f05c(State *s, Entry *values, int count);
extern void func_ov002_022b2660(int x, int y, int z, int s);
typedef struct { unsigned w; unsigned short h; } Raw;
typedef struct { unsigned mode:3; unsigned rest:29; } Mode;
#define WORD(off) (*(int *)(data_02104f4c + (off)))
#define INDEX (((unsigned)WORD(0xa64) & 0x1f00000) >> 20)
#define MODE (((Mode *)(data_02104f4c + 4))->mode)
static inline void setPos(Raw *r, int x, int y) { r->w = (r->w & 0xfe00ff00) | (y & 0xff) | ((x & 0x1ff) << 16); }
#define POS(x,y) setPos(&r,x,y)
static inline void setTile(Raw *r, int z) { r->h = (r->h & ~0x3ff) | (z / 128); }
#define TILE(z) setTile(&r,z)
#define DRAW func_0207f05c(&data_ov002_022d0f98, (Entry *)&r, 1)
void func_ov002_022b26fc(char *self) {
    Raw r;
    unsigned short *level;
    int *base;
    unsigned short index;
    int x, n;
    int shift;
    if (*(int *)(self + 0x38) < 8) return;
    r.w = 0x40000000;
    r.h = 0x8000;
    level = (func_02034784() == 2 && *(int *)(data_021040ac + 0xbac) < 0) ? &data_021059a4 : &data_0210599e;
    base = (func_02034784() == 2 && *(int *)(data_021040ac + 0xbac) < 0) ? &data_021059a8 : &data_021059a0;
    n = *level;
    if ((unsigned)n > 99) n = 99;
    x = 0x66;
    do {
        POS(x,0x7b);
        TILE(0x10900 + (n % 10) * 128);
        DRAW;
        x -= 10;
        n /= 10;
    } while (n != 0);
    {
        int cursor, value;
        value = func_020117ac(*level) - *base;
        if (value < 0) value = 0;
        cursor = 0xc0;
        do {
            POS(cursor,0x7b);
            TILE(0x10900 + (value % 10) * 128);
            DRAW;
            value /= 10;
            cursor -= 10;
        } while (value != 0);
    }
    if (INDEX) {
        unsigned rank;
        int *points;
        index = (unsigned short)INDEX;
        rank = *(unsigned short *)(data_021059cc + (index - 1) * 8);
        if (rank > 2) rank = 2;
        points = (int *)(data_021059d0 + (index - 1) * 8);
        n = rank + 1;
        x = 0x66;
        do {
            POS(x,0x8b);
            TILE(0x10900 + (n % 10) * 128);
            DRAW;
            x -= 10;
            n /= 10;
        } while (n != 0);
        rank = *(unsigned short *)(data_021059cc + (index - 1) * 8);
        n = *points;
        {
            int cursor, value;
            value = *(unsigned short *)((char *)data_ov002_022cc822 + index * 8 + rank * 2) - n;
            if (value < 0) value = 0;
            cursor = 0xc0;
            do {
                POS(cursor,0x8b);
                TILE(0x10900 + (value % 10) * 128);
                DRAW;
                value /= 10;
                cursor -= 10;
            } while (value != 0);
        }
    }
    r.w &= ~0xc00;
    r.h = (r.h & ~0xf000) | 0x9000;
    n = WORD(0xa60);
    x = 0xc0;
    do {
        POS(x,0x9b);
        TILE(0x10900 + (n % 10) * 128);
        DRAW;
        n /= 10;
        x -= 10;
    } while (n != 0);
    r.w &= ~0xc00;
    r.h = (r.h & ~0xf000) | 0xb000;
    if (*(int *)(self + 0x28) > 0 || *(int *)(self + 0x3c)) {
        POS(0xe0,0x10);
        TILE(0x10300 + (*(int *)(self + 0x20) == 1) * 128);
        DRAW;
    }
    if (*(int *)(self + 0x28) + 0x68 < (*(int *)(self + 0x24) << 4) || *(int *)(self + 0x3c)) {
        POS(0xe0,0x69);
        TILE(0x10300 + (*(int *)(self + 0x20) == 2) * 128);
        r.w = (r.w & 0xc1fffcff) | 0x20000000;
        DRAW;
    }
    if (*(int *)(self + 0x3c)) {
        POS(0xe0, func_020b3870(0x39 * *(int *)(self + 0x28), (*(int *)(self + 0x24) << 4) - 0x68) + 0x20);
        TILE(0x10300 + ((*(int *)(self + 0x20) == 3) + 2) * 128);
        DRAW;
    }
    *(int *)(self + 0x20) = 0;
    r.w = 0x40004000;
    shift = 0;
    r.h = 0xa000;
    if (MODE > 1) shift = 1;
    POS(0x7a,shift + 0x78);
    TILE(0xf980);
    DRAW;
    POS(0x7a,shift + 0x80);
    TILE(0xfa00);
    DRAW;
    POS(0xcc,0x80);
    TILE(0xfa80);
    DRAW;
    if (INDEX) {
        POS(0x7a,shift + 0x88);
        TILE(0xf980);
        DRAW;
        POS(0x7a,shift + 0x90);
        TILE(0xfa00);
        DRAW;
        POS(0xcc,0x90);
        TILE(0xfa80);
        DRAW;
    }
    func_ov002_022b2660(0x80 - *(int *)(self + 0x5c) / 2, 0, 0x10500, 7);
    func_ov002_022b2660(0x1e, (MODE != 0) + 0x7c, 0x10e00, 8);
    func_ov002_022b2660(0x1e, 0x9b, 0x11200, 9);
    if (INDEX) func_ov002_022b2660(0x1e, (MODE != 0) + 0x8c, 0x11600, 8);
}
