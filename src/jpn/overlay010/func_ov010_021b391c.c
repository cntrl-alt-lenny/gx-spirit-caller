/* The overlay's scene: set-up, the two fades, the per-frame draw and the exit.
 * The three variables below belong to this file. The functions here reach the
 * later two by an offset from the first, which mwccarm does only for variables
 * defined in the same file; every other file uses data_ov010_021b8c44 alone. */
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

Heap data_ov010_021b8c08 = {0};
Loader data_ov010_021b8c18 = {0};
View data_ov010_021b8c44 = {0};

typedef int (*Step)(void);
extern struct { char pad[0xb6c]; int index; char padb70[0x30]; int fieldba0; } data_02103fcc;
extern struct { char pad[0x1c]; int field; } data_02104e3c;
extern struct { int pad; u32 flags:3; u32 rest:29; } data_02104e6c;
/* Fill32 is an assembly fill routine with value, destination and size in r0-r2. */
extern void Fill32(int value, void *dest, int size);
extern void func_0207ddc8(Heap *heap, int a, int b);
extern void func_02005910(void);
extern void func_0208d0fc(int a0);
extern void func_02094410(int value, void *dest, unsigned int size);
extern int func_0208cba8(void);
extern void func_0208d944(int v);
extern void func_0208d7d8(int v);
extern void func_0208d6c4(int v);
extern void func_0208c7e4(u32 a, u32 b, u32 c);
extern void func_02005be0(int flags);
extern void func_0207f338(void);
extern int func_0207f050(void *p, int start, int count, int bank);
extern void func_0207e7d0(Loader *self);
extern void func_02001a14(int mask);
extern int func_0202ada4(int a0);
extern void func_0202adc8(int arg0);
extern char *func_0202c8e8(void);
extern void func_ov010_021b524c(void);
extern int func_ov010_021b71c0(void);
extern void func_ov010_021b2af8(void);
extern void func_ov010_021b31ac(int a, int b, int c);
extern void func_ov010_021b5798(void);
extern void func_ov010_021b789c(void);
extern void func_0208c79c(u16 *reg, int value);
extern void func_0208c858(void);
extern int func_ov010_021b5b3c(void);
extern int func_ov010_021b7c60(void);
extern void func_0207eb80(Sprites *s);
extern void func_0207ecac(Sprites *s);
extern int func_0207ef74(Sprites *s, u16 *p, int count);
extern u16 data_ov010_021b8cb4[];
extern int func_ov010_021b3068(u16 **out, int tile, int level);
extern int func_ov010_021b5c88(void);
extern int func_ov010_021b7dac(void);
extern int func_ov010_021b6414(void);
extern int func_ov010_021b8414(void);
extern void func_0202aeec(void);
extern int func_ov010_021b64e4(void);
extern int func_ov010_021b8508(void);
extern void func_02001b84(void);
extern void func_020068fc(void);
extern int func_02000ef8(void);
extern void func_020057c0(void *arg);

int func_ov010_021b391c(int mode) {
    u32 value;
    volatile u16 *bg;
    *(volatile u32 *)0x04000000 &= ~0x1f00;
    *(volatile u16 *)0x04000050 = 0;
    Fill32(0, &data_ov010_021b8c44, sizeof(View));
    func_0207ddc8(&data_ov010_021b8c08, data_02104e3c.field, 4);
    func_02005910();
    func_0208d0fc(0x1ff);
    func_02094410(0, (void *)0x06800000, 0xa4000);
    func_0208cba8();
    *(volatile u16 *)0x04000304 |= 0x8000;
    func_02094410(0x200, (void *)0x07000000, 0x400);
    func_02094410(0, (void *)0x05000000, 0x400);
    func_0208d944(1);
    *(volatile u32 *)0x04000000 &= ~0x07000000;
    *(volatile u32 *)0x04000000 &= ~0x38000000;
    func_0208d0fc(2);
    func_0208d7d8(0x30);
    func_0208d6c4(0x40);
    func_0208c7e4(1,0,0);
    bg = (volatile u16 *)0x04000008;
    value = bg[0];
    value &= 0x43;
    value |= 0x238c;
    bg[0] = value;
    value = bg[1];
    value &= 0x43;
    value |= 0x2210;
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
    func_02005be0(1);
    func_0207f338();
    func_0207f050(&data_ov010_021b8c44.sprites,0,0x80,0);
    func_0207e7d0(&data_ov010_021b8c18);
    func_02001a14(15);
    func_0202ada4((int)data_ov010_021b8c44.text);
    data_ov010_021b8c44.text[0] = data_02104e6c.flags;
    func_0202adc8(data_ov010_021b8c44.text[0]);
    data_ov010_021b8c44.archive = func_0202c8e8();
    data_ov010_021b8c44.mode = mode;
    switch (mode) {
    case 1: func_ov010_021b524c(); break;
    case 2: func_ov010_021b71c0(); break;
    }
    func_ov010_021b2af8();
    return 1;
}

int func_ov010_021b3b38(void) { return func_ov010_021b391c(1); }

int func_ov010_021b3b48(void) { return func_ov010_021b391c(2); }

int func_ov010_021b3b58(void) {
    func_ov010_021b31ac(3, 1, 0);
    func_ov010_021b31ac(0, 1, 5);
    switch (data_ov010_021b8c44.mode) {
    case 1: func_ov010_021b5798(); break;
    case 2: func_ov010_021b789c(); break;
    case 3: break;
    }
    data_ov010_021b8c44.fadeLength = 81920;
    data_ov010_021b8c44.fade = 81920;
    func_0208c79c((u16 *)0x0400006c, -16);
    func_0208c79c((u16 *)0x0400106c, -16);
    return 1;
}

int func_ov010_021b3be4(void) {
    View *view = &data_ov010_021b8c44;
    int ret = 0;
    int v;
    *(volatile u32 *)0x04000000 = (*(volatile u32 *)0x04000000 & ~0x1f00) | 0x1800;
    *(volatile u16 *)0x04000008 = (*(volatile u16 *)0x04000008 & ~3) | 3;
    *(volatile u16 *)0x0400000a = (*(volatile u16 *)0x0400000a & ~3) | 1;
    *(volatile u16 *)0x0400000c = (*(volatile u16 *)0x0400000c & ~3) | 2;
    *(volatile u16 *)0x0400000e = (*(volatile u16 *)0x0400000e & ~3) | 3;
    func_0208c858();
    v = data_ov010_021b8c44.fade - 4096;
    data_ov010_021b8c44.fade = v;
    if (v < 0) view->fade = 0;
    func_0208c79c((u16 *)0x0400006c, -(view->fade << 4) / view->fadeLength);
    if (view->fade == 0) {
        func_0208c79c((u16 *)0x0400006c, 0);
        ret = 1;
    }
    switch (view->mode) {
    case 1: func_ov010_021b5b3c(); break;
    case 2: func_ov010_021b7c60(); break;
    case 3: break;
    }
    return ret;
}

int func_ov010_021b3cd8(void) {
    u16 *out = data_ov010_021b8cb4;
    int ret = 0;
    View *view = &data_ov010_021b8c44;
    int count = 0;
    func_0207ecac(&data_ov010_021b8c44.sprites);
    func_0207eb80(&data_ov010_021b8c44.sprites);
    count += func_ov010_021b3068(&out, 0, data_ov010_021b8c44.blend);
    switch (data_ov010_021b8c44.mode) {
    case 1: ret = func_ov010_021b5c88(); break;
    case 2: ret = func_ov010_021b7dac(); break;
    case 3: break;
    }
    if (count > 0) func_0207ef74(&view->sprites, data_ov010_021b8cb4, (u16)count);
    if (ret == 1) {
        data_ov010_021b8c44.fadeLength = 0x14000;
        data_ov010_021b8c44.fade = 0x14000;
    }
    return ret;
}

int func_ov010_021b3da0(void) {
    unsigned int reg = 0x04000000;
    View *view = &data_ov010_021b8c44;
    int ret = 0;
    int v;
    v = data_ov010_021b8c44.fade - 0x1000;
    data_ov010_021b8c44.fade = v;
    if (v < 0) view->fade = 0;
    v = -(view->fade << 4) / view->fadeLength;
    func_0208c79c((u16 *)0x0400006c, -16 - v);
    if (view->fade == 0) {
        v = *(unsigned int *)reg;
        v &= ~0x1f00;
        *(unsigned int *)reg = v;
        func_0208c79c((u16 *)(reg + 0x6c), -16);
        ret = 1;
    }
    switch (view->mode) {
    case 1: func_ov010_021b6414(); break;
    case 2: func_ov010_021b8414(); break;
    case 3: break;
    }
    return ret;
}

int func_ov010_021b3e50(void) {
    func_0202aeec();
    switch (data_ov010_021b8c44.mode) {
    case 1:
        func_ov010_021b64e4();
        break;
    case 2:
        func_ov010_021b8508();
        break;
    case 3:
        break;
    }
    func_02001b84();
    func_020068fc();
    return 1;
}

int func_ov010_021b3e98(Step *steps) {
    Step step = steps[data_02103fcc.index];
    if (step) {
        if (step()) {
            data_02103fcc.index++;
        }
        return 0;
    }
    if (data_ov010_021b8c44.next) {
        data_02103fcc.fieldba0 = 0;
        func_020057c0(data_ov010_021b8c44.next);
        return 0;
    }
    return !func_02000ef8();
}
