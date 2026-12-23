/* The overlay's scene: set-up, the two fades, the per-frame draw and the exit.
 * The three variables below belong to this file. The functions here reach the
 * later two by an offset from the first, which mwccarm does only for variables
 * defined in the same file; every other file uses data_ov010_021b8d44 alone. */
typedef unsigned int u32;
typedef unsigned short u16;
typedef struct {
    void *vtable;
    int unk04, unk08, state;
} Heap;

typedef struct {
    int unk00, unk04, unk08, unk0c, unk10, unk14, unk18;
    char unk1c[0x10];
} Loader;

typedef struct {
    int index;
    unsigned short first, last, previous, other, pad0c, saved;
    int unk10;
    int active;
    int unk18;
} Sprites;

typedef struct {
    int mode;             /* 1 and 2 pick the screen */
    Sprites sprites;
    int text[15];         /* text[0] holds the language */
    char *archive;
    int blend;
    int fade;
    int fadeLength;
    void *next;           /* the scene that follows */
} View;

Heap data_ov010_021b8d08 = {0};
Loader data_ov010_021b8d18 = {0};
View data_ov010_021b8d44 = {0};

typedef int (*Step)(void);
extern struct { char pad[0xb6c]; int index; char padb70[0x30]; int fieldba0; } data_021040ac;
extern struct { char pad[0x1c]; int field; } data_02104f1c;
extern struct { int pad; u32 flags:3; u32 rest:29; } data_02104f4c;
/* Fill32 is an assembly fill routine with value, destination and size in r0-r2. */
extern void Fill32(int value, void *dest, int size);
extern void func_0207deb0(Heap *heap, int a, int b);
extern void func_0200592c(void);
extern void func_0208d1e4(int a0);
extern void func_02094504(int value, void *dest, unsigned int size);
extern int func_0208cc90(void);
extern void func_0208da2c(int v);
extern void func_0208d8c0(u16 v);
extern void func_0208d7ac(u16 v);
extern void func_0208c8cc(u32 a, u32 b, u32 c);
extern void func_02005bfc(int flags);
extern void func_0207f420(void);
extern int func_0207f138(void *p, int start, int count, int bank);
extern void func_0207e8b8(Loader *self);
extern void func_02001a34(int mask);
extern int func_0202adf8(int a0);
extern void func_0202ae1c(int arg0);
extern char *func_0202c93c(void);
extern void func_ov010_021b534c(void);
extern void func_ov010_021b72c0(void);
extern void func_ov010_021b2bf8(void);
extern void func_ov010_021b32ac(int a, int b, int c);
extern void func_ov010_021b5898(void);
extern void func_ov010_021b799c(void);
extern void func_0208c884(u16 *reg, int value);
extern void func_0208c940(void);
extern int func_020b3870(int a, int b);
extern void func_ov010_021b5c3c(void);
extern void func_ov010_021b7d60(void);
extern void func_0207ec68(Sprites *s);
extern void func_0207ed94(Sprites *s);
extern int func_0207f05c(Sprites *s, u16 *p, u16 count);
extern u16 data_ov010_021b8db4[];
extern int func_ov010_021b3168(u16 **out, int tile, int level);
extern int func_ov010_021b5d88(void);
extern int func_ov010_021b7eac(void);
extern int func_ov010_021b6514(void);
extern int func_ov010_021b8514(void);
extern void func_0202af40(void);
extern void func_ov010_021b65e4(void);
extern void func_ov010_021b8608(void);
extern void func_02001ba4(void);
extern void func_02006918(void);
extern int func_02000ef8(void);
extern void func_020057dc(void *arg);

int func_ov010_021b3a1c(int mode) {
    u32 value;
    u32 bg1;
    volatile u16 *bg;
    *(volatile u32 *)0x04000000 &= ~0x1f00;
    *(volatile u16 *)0x04000050 = 0;
    Fill32(0, &data_ov010_021b8d44, sizeof(View));
    func_0207deb0(&data_ov010_021b8d08, data_02104f1c.field, 4);
    func_0200592c();
    func_0208d1e4(0x1ff);
    func_02094504(0, (void *)0x06800000, 0xa4000);
    func_0208cc90();
    *(volatile u16 *)0x04000304 |= 0x8000;
    func_02094504(0x200, (void *)0x07000000, 0x400);
    func_02094504(0, (void *)0x05000000, 0x400);
    func_0208da2c(1);
    *(volatile u32 *)0x04000000 &= ~0x07000000;
    *(volatile u32 *)0x04000000 &= ~0x38000000;
    func_0208d1e4(2);
    func_0208d8c0(0x30);
    func_0208d7ac(0x40);
    func_0208c8cc(1,0,0);
    bg1 = 0x2210;
    bg = (volatile u16 *)0x04000008;
    value = bg[0];
    value &= 0x43;
    value |= 0x238c;
    bg[0] = value;
    value = bg[1];
    value &= 0x43;
    value |= bg1;
    bg[1] = value;
    value = bg[2];
    value &= 0x43;
    value |= 0x118;
    bg[2] = value;
    value = bg[3];
    value &= 0x43;
    value |= 0x84;
    bg[3] = value;
    *(volatile u32 *)0x04000000 = (*(volatile u32 *)0x04000000 & 0xffcfffef) | 0x10;
    *(volatile u32 *)0x04000000 &= 0xffbfff9f;
    func_02005bfc(1);
    func_0207f420();
    func_0207f138(&data_ov010_021b8d44.sprites,0,0x80,0);
    func_0207e8b8(&data_ov010_021b8d18);
    func_02001a34(15);
    func_0202adf8((int)data_ov010_021b8d44.text);
    data_ov010_021b8d44.text[0] = data_02104f4c.flags;
    func_0202ae1c(data_ov010_021b8d44.text[0]);
    data_ov010_021b8d44.archive = func_0202c93c();
    data_ov010_021b8d44.mode = mode;
    switch (mode) {
    case 1: func_ov010_021b534c(); break;
    case 2: func_ov010_021b72c0(); break;
    }
    func_ov010_021b2bf8();
    return 1;
}

int func_ov010_021b3c38(void) { return func_ov010_021b3a1c(1); }

int func_ov010_021b3c48(void) { return func_ov010_021b3a1c(2); }

int func_ov010_021b3c58(void) {
    func_ov010_021b32ac(3, 1, 0);
    func_ov010_021b32ac(0, 1, 5);
    switch (data_ov010_021b8d44.mode) {
    case 1: func_ov010_021b5898(); break;
    case 2: func_ov010_021b799c(); break;
    case 3: break;
    }
    data_ov010_021b8d44.fadeLength = 81920;
    data_ov010_021b8d44.fade = 81920;
    func_0208c884((u16 *)0x0400006c, -16);
    func_0208c884((u16 *)0x0400106c, -16);
    return 1;
}

int func_ov010_021b3ce4(void) {
    char *reg = (char *)0x04000000;
    View *view = &data_ov010_021b8d44;
    int ret = 0;
    int v;
    *(int *)reg = (*(int *)reg & ~7936) | 6144;
    *(unsigned short *)(reg + 8) = (*(unsigned short *)(reg + 8) & ~3) | 3;
    *(unsigned short *)(reg + 10) = (*(unsigned short *)(reg + 10) & ~3) | 1;
    *(unsigned short *)(reg + 12) = (*(unsigned short *)(reg + 12) & ~3) | 2;
    *(unsigned short *)(reg + 14) = (*(unsigned short *)(reg + 14) & ~3) | 3;
    func_0208c940();
    v = data_ov010_021b8d44.fade - 4096;
    data_ov010_021b8d44.fade = v;
    if (v < 0) view->fade = 0;
    func_0208c884((u16 *)0x0400006c, func_020b3870(-(view->fade << 4), view->fadeLength));
    if (view->fade == 0) {
        func_0208c884((u16 *)0x0400006c, 0);
        ret = 1;
    }
    switch (view->mode) {
    case 1: func_ov010_021b5c3c(); break;
    case 2: func_ov010_021b7d60(); break;
    case 3: break;
    }
    return ret;
}

int func_ov010_021b3dd8(void) {
    u16 *out = data_ov010_021b8db4;
    int ret = 0;
    View *view = &data_ov010_021b8d44;
    int count = 0;
    func_0207ed94(&data_ov010_021b8d44.sprites);
    func_0207ec68(&data_ov010_021b8d44.sprites);
    count += func_ov010_021b3168(&out, 0, data_ov010_021b8d44.blend);
    switch (data_ov010_021b8d44.mode) {
    case 1: ret = func_ov010_021b5d88(); break;
    case 2: ret = func_ov010_021b7eac(); break;
    case 3: break;
    }
    if (count > 0) func_0207f05c(&view->sprites, data_ov010_021b8db4, (u16)count);
    if (ret == 1) {
        data_ov010_021b8d44.fadeLength = 0x14000;
        data_ov010_021b8d44.fade = 0x14000;
    }
    return ret;
}

int func_ov010_021b3ea0(void) {
    unsigned int reg = 0x04000000;
    View *view = &data_ov010_021b8d44;
    int ret = 0;
    int v;
    v = data_ov010_021b8d44.fade - 0x1000;
    data_ov010_021b8d44.fade = v;
    if (v < 0) view->fade = 0;
    v = func_020b3870(-(view->fade << 4), view->fadeLength);
    func_0208c884((u16 *)0x0400006c, -16 - v);
    if (view->fade == 0) {
        v = *(unsigned int *)reg;
        v &= ~0x1f00;
        *(unsigned int *)reg = v;
        func_0208c884((u16 *)(reg + 0x6c), -16);
        ret = 1;
    }
    switch (view->mode) {
    case 1: func_ov010_021b6514(); break;
    case 2: func_ov010_021b8514(); break;
    case 3: break;
    }
    return ret;
}

int func_ov010_021b3f50(void) {
    func_0202af40();
    switch (data_ov010_021b8d44.mode) {
    case 1:
        func_ov010_021b65e4();
        break;
    case 2:
        func_ov010_021b8608();
        break;
    case 3:
        break;
    }
    func_02001ba4();
    func_02006918();
    return 1;
}

int func_ov010_021b3f98(Step *steps) {
    Step step = steps[data_021040ac.index];
    if (step) {
        if (step()) {
            data_021040ac.index++;
        }
        return 0;
    }
    if (data_ov010_021b8d44.next) {
        data_021040ac.fieldba0 = 0;
        func_020057dc(data_ov010_021b8d44.next);
        return 0;
    }
    return !func_02000ef8();
}
