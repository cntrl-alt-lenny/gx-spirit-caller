/* The overlay's screen: set-up, the per-frame steps and the fades around them.
 * All functions share the four variables defined here. */
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct { void *vtable; int a, b, state; } Heap;
typedef struct { int index; u16 first, last, previous, other, pad0c, saved; int pad10, active; } Cell;
typedef struct { int attr; u16 flags; u16 pad; } Sprite;
typedef struct { Cell cell; int pad18; Sprite sprites[128]; } Bank;
typedef struct { int f0, f4, f8, fc, f10, f14, f18; char sub[4]; char pad20[0xc]; } Loader;
typedef struct { u16 h_0; char pad[2]; char *p_4; } Archive;
typedef struct {
    void *handle;
    char pad04[0x10];
    u16 mode : 4;
    u16 enabled : 1;
    u16 rest14 : 11;
    u16 pad16;
    u32 low18 : 14;
    u32 kind : 3;
    u32 rest18 : 15;
    u32 a : 8;
    u32 b : 8;
    u32 rest1c : 16;
    char pad20[8];
} Config;
typedef struct { u16 side : 1, next : 1, skip : 1, pending : 1; } Flags;
typedef struct {
    int mode, option, duration, time;
    Bank banks[2];
    Loader loader;
    void *tiles, *cells;
    Archive *archive;
    int *layout;
    int animation[21];
    int entries[2][2];
    int text[15];
    int offsets[8][2];
    u16 palette[16];
    int frames;
    void *file;
    Config config;
    Flags flags;
} Screen;

/* Four separate variables: mwccarm reaches the later ones through the address of
 * the first. func_ov018_021ab1c4 clears Screen as one block. */
Heap data_ov018_021ad860 = {0};
int data_ov018_021ad870[5] = {0};
int data_ov018_021ad884[9] = {0};
Screen data_ov018_021ad8a8 = {0};

typedef struct { u32 low8:8; u32 mode:5; u32 high:19; } DisplayControl;
typedef struct { short left, top, right, bottom; } Rect;
typedef struct { u32 a, b; char pad8[0x14]; struct { u32 low8:8; u32:24; }; char pad20[4]; struct { u32:17; u32 mid4:4; u32:11; }; } state_t;
typedef struct { char pad0[0x34]; int page; int pad38; int result; } GameState;
typedef struct { u32 language:3; } Settings;

extern GameState data_021040ac[];
extern u32 data_02104f4c[];
extern state_t data_02102c90;
extern struct { char pad[0x54]; u16 pressed, repeat; } data_02104bac;
extern struct { char pad[0x1c]; int f1c; } data_02104f1c;
extern int data_ov018_021ad738[][8];
/* Four files per sprite set, per mode. */
extern int data_ov018_021ad798[][2][4], data_ov018_021ad79c[][2][4], data_ov018_021ad7a0[][2][4], data_ov018_021ad7a4[][2][4];
extern const u16 data_ov018_021ad2e4[], data_ov018_021ad2f0[], data_ov018_021ad2fc[], data_ov018_021ad308[];

static inline int getLanguage(void) {
    return ((Settings *)&data_02104f4c[1])->language;
}

/* Fill32 is an assembly entry with three actual arguments. */
extern void Fill32(int value, void *dest, int size);
extern void Task_Invoke(void *p);
extern void func_02001a34(int mask);
extern void func_02001bc8(u16 *,u16,u16);
extern void func_02001c98(u32,u32);
extern void func_02001d0c(state_t *,int,int);
extern void func_02001d68(int);
extern void func_02001e40(void *,int *,int *);
extern void func_02004f58(state_t *,char *,int,int,int,int);
extern void func_02005088(state_t *,char *,int,int,int,int);
extern int func_020054a4(char *,int);
extern void func_02005800(void (*callback)(void));
extern void func_020058b4(void);
extern void func_0200592c(void);
extern void func_02005bfc(int flags);
extern void func_0200612c(int *out_a, int *out_b);
extern u32 func_02006164(void);
extern u32 func_02006194(void);
extern void *func_02006c0c(int arc, int mode, int z);
extern int func_02008548(void);
extern int func_02008598(void);
extern void func_020085e4(void);
extern int func_0201d47c(void *cfg);
extern int func_0201e5b8(void *cfg);
extern int func_0201ed3c(int a, int b);
extern int func_0201ed74(int a, int b);
extern int func_0201edac(int *out, int cfg);
extern int func_0201ede4(int *out, int cfg);
extern int func_0202adf8(int a0);
extern char *func_0202c0c0(int id);
extern int func_02036590(u32,int);
extern int func_02037208(int,int,int,int);
extern int func_020373cc(int,int,int,int);
extern int func_020379f8(int);
extern int func_02037b34(void);
extern void func_0207deb0(Heap *heap,int a,int b);
extern int NNS_G2dGetAnimSequenceByIdx(Archive *,u32);
extern int NNS_G2dGetCellDataByIdx(int *,unsigned);
extern void func_0207e8b8(Loader *self);
extern int func_0207ec28(int glyph);
extern void func_0207ec68(Cell *);
extern void func_0207ed94(Cell *);
extern int func_0207f05c(void *,void *,int);
extern int func_0207f138(void *p,int a,int b,int c);
extern void func_0207f420(void);
extern void func_0207f510(int s, int b, int c, void *d);
extern void func_0207f610(int s, int b, int c, void *d);
extern void NNS_G2dInitImagePaletteProxy(int *);
extern void NNS_G2dInitImageProxy(int *);
extern int NNS_G2dMakeCellToOams(Sprite *out, u32 count, void *cell, void *matrix, int *offset, u16 index, int mode);
extern void NNS_G2dSetCellAnimationSpeed(void *,int);
extern void NNS_G2dTickCellAnimation(void *pal, int len);
extern void NNS_G2dInitCellAnimation(int *,void *,int);
extern void func_0208c884(int reg, int val);
extern void func_0208c8cc(u32 a,u32 b,u32 c);
extern void func_0208c940(void);
extern int func_0208cc90(void);
extern void func_0208d030(int v);
extern void func_0208d0bc(int v);
extern void func_0208d138(int v);
extern void func_0208d1e4(int a0);
extern void func_0208d7ac(int v);
extern void func_0208da2c(int v);
extern int func_0208df60(void);
extern int func_0208e220(void);
extern void func_0208e2f4(volatile u16 *,int,int);
extern void func_0208e318(int *,int,int,int,int);
extern void func_020944a4(void *src, int dst, int len);
extern void func_02094504(u32 value,void *dest,u32 size);
extern void func_ov018_021ad118(u16 *src, u16 *dst, u32 packed);
extern void func_ov018_021ad1f4(u16 *src, u16 *dst, u32 packed);

/* Vertical-blank step: write the eight background scroll positions; load a waiting background file. */
void func_ov018_021aa4a0(void) {
    Screen *screen = &data_ov018_021ad8a8;
    *(volatile unsigned int *)0x04000010 = (data_ov018_021ad8a8.offsets[0][0] & 0x1ff) | ((data_ov018_021ad8a8.offsets[0][1] << 16) & 0x1ff0000);
    *(volatile unsigned int *)0x04000014 = (data_ov018_021ad8a8.offsets[1][0] & 0x1ff) | ((data_ov018_021ad8a8.offsets[1][1] << 16) & 0x1ff0000);
    *(volatile unsigned int *)0x04000018 = (data_ov018_021ad8a8.offsets[2][0] & 0x1ff) | ((data_ov018_021ad8a8.offsets[2][1] << 16) & 0x1ff0000);
    *(volatile unsigned int *)0x0400001c = (data_ov018_021ad8a8.offsets[3][0] & 0x1ff) | ((data_ov018_021ad8a8.offsets[3][1] << 16) & 0x1ff0000);
    *(volatile unsigned int *)0x04001010 = (data_ov018_021ad8a8.offsets[4][0] & 0x1ff) | ((data_ov018_021ad8a8.offsets[4][1] << 16) & 0x1ff0000);
    *(volatile unsigned int *)0x04001014 = (data_ov018_021ad8a8.offsets[5][0] & 0x1ff) | ((data_ov018_021ad8a8.offsets[5][1] << 16) & 0x1ff0000);
    *(volatile unsigned int *)0x04001018 = (data_ov018_021ad8a8.offsets[6][0] & 0x1ff) | ((data_ov018_021ad8a8.offsets[6][1] << 16) & 0x1ff0000);
    *(volatile unsigned int *)0x0400101c = (data_ov018_021ad8a8.offsets[7][0] & 0x1ff) | ((data_ov018_021ad8a8.offsets[7][1] << 16) & 0x1ff0000);
    if (data_ov018_021ad8a8.flags.pending == 1) {
        func_0201e5b8(&screen->config);
        Task_Invoke(screen->file);
        screen->file = 0;
        screen->flags.pending = 0;
    }
}

/* Load background file "index" and prepare it for layer "mode" of one display; copy it now or at the next blank. */
void func_ov018_021aa5fc(int index, int mode, int side, int immediate) {
    Screen *screen = &data_ov018_021ad8a8;
    Config *cfg = &data_ov018_021ad8a8.config;
    if (data_ov018_021ad8a8.file != 0) {
        Task_Invoke(screen->file);
        screen->file = 0;
    }
    screen->file = func_02006c0c(data_ov018_021ad738[data_021040ac[0].page][index], 4, 0);
    func_0201d47c(cfg);
    cfg->mode = (u16)mode;
    switch (mode) {
    case 0: case 5: cfg->kind = side == 0 ? 0 : 2; break;
    case 1: case 6: cfg->kind = side == 0 ? 1 : 3; break;
    case 2: case 7: cfg->kind = 2; break;
    case 3: case 8: cfg->kind = 3; break;
    }
    cfg->handle = screen->file;
    cfg->enabled = 1;
    if (immediate == 1 && screen->file != 0) {
        func_0201e5b8(cfg);
        Task_Invoke(screen->file);
        screen->file = 0;
        screen->flags.pending = 0;
    } else {
        screen->flags.pending = 1;
    }
}

/* Load background file a0 and copy it to layer a1 at once. */
void func_ov018_021aa794(int a0, int a1, int unused) {
    Config cfg;
    void *h = func_02006c0c(data_ov018_021ad738[data_021040ac[0].page][a0], 4, 0);
    func_0201d47c(&cfg);
    cfg.mode = (u16)a1;
    cfg.handle = h;
    cfg.enabled = 0;
    func_0201e5b8(&cfg);
    Task_Invoke(h);
}

/* The language to use: the saved setting, or for sel 1 the page (0 to 2). */
int func_ov018_021aa818(int sel) {
    if (sel != 1) {
        return getLanguage();
    }
    switch (data_021040ac[0].page) {
    case 0: return 0;
    case 1: return 1;
    case 2: return 2;
    }
    return 0;
}

/* Load the tiles and the palette of sprite set a0. */
void func_ov018_021aa880(int a0, int a1, int a2, int a3) {
    int s1;
    int s0;
    int mode = func_ov018_021aa818(a0);
    int h1;
    int h2;
    h1 = func_0201edac(&s1, data_ov018_021ad798[mode][a0][0]);
    func_0207f610(s1, a2, a1, data_ov018_021ad884);
    Task_Invoke((void *)h1);
    h2 = func_0201ede4(&s0, data_ov018_021ad79c[mode][a0][0]);
    func_0207f510(s0, a3, a1, data_ov018_021ad870);
    Task_Invoke((void *)h2);
}

/* Load the two layout files of sprite set a0. */
void func_ov018_021aa920(int a0, int *out1, int *out2, int a3, int a4) {
    int mode = func_ov018_021aa818(a0);
    *out1 = func_0201ed74(a3, data_ov018_021ad7a0[mode][a0][0]);
    *out2 = func_0201ed3c(a4, data_ov018_021ad7a4[mode][a0][0]);
}

/* Free both pointers and clear them. */
void func_ov018_021aa978(void **a, void **b) {
    if (*a != 0) {
        Task_Invoke(*a);
        *a = 0;
    }
    if (*b != 0) {
        Task_Invoke(*b);
        *b = 0;
    }
}

/* Write the highlight palette, pulsing over 60 frames. */
void func_ov018_021aa9b8(u16 *dst) {
    Screen *screen = &data_ov018_021ad8a8;
    int phase = (data_ov018_021ad8a8.frames >> 12) % 60;
    int scale;
    if (phase < 30) {
        scale = phase * 255 / 30;
    } else {
        scale = (60 - phase) * 255 / 30;
    }
    func_ov018_021ad118(&screen->palette[1], dst, ((u16)scale << 16) | 0xb);
}

/* Write the highlight palette, blinking. */
void func_ov018_021aaa3c(u16 *dst) {
    Screen *screen = &data_ov018_021ad8a8;
    u16 scale = ((data_ov018_021ad8a8.frames >> 12) & 2) ? 0xff : 0;
    func_ov018_021ad1f4(&screen->palette[1], dst, (scale << 16) | 0xc);
}

/* Draw a sprite bank at (x, y); return how many sprites it used. */
int func_ov018_021aaa88(Bank *bank, Sprite **a1, int a2, int a3, int a4) {
    int pos[2];
    int r = func_0207ec28((int)bank);
    int ret;
    pos[0] = a3 << 12;
    pos[1] = a4 << 12;
    ret = NNS_G2dMakeCellToOams(*a1, (unsigned short)r, (void *)a2, 0, pos, 0, 0);
    *a1 += ret;
    return ret;
}

/* Draw the second choice (or the only one). */
int func_ov018_021aaaf0(Bank *bank, Sprite **a1) {
    Screen *screen = &data_ov018_021ad8a8;
    int mode;
    int sub;
    int ret;

    if (!data_ov018_021ad8a8.flags.side) {
        sub = 0x88;
        mode = (screen->option == 1) ? 1 : 0;
    } else {
        sub = 0x58;
        mode = 1;
    }
    ret = func_ov018_021aaa88(bank, a1, screen->entries[1][mode], 0x80, sub);
    if (mode == 1) {
        switch (screen->mode) {
        case 0xc:
        case 0xe:
            func_ov018_021aa9b8((u16 *)0x5000602);
            break;
        case 0xf:
            func_ov018_021aaa3c((u16 *)0x5000602);
            break;
        }
    } else {
        func_020944a4(screen->palette, 0x5000600, 0x20);
    }
    if (screen->mode == 0xc) {
        func_020944a4(screen->palette, 0x5000620, 0x20);
    }
    return ret;
}

/* Draw the first choice, unless there is only one. */
int func_ov018_021aabd8(Bank *bank, Sprite **a1) {
    Screen *screen = &data_ov018_021ad8a8;
    Sprite *cell = *a1;
    int mode;
    int n = 0;
    int i;

    if (!data_ov018_021ad8a8.flags.side) {
        mode = (screen->option == 0) ? 1 : 0;
        n = func_ov018_021aaa88(bank, a1, screen->entries[0][mode], 0x80, 0x58);
        for (i = 0; i < n; i++) {
            cell->attr &= ~0xc00;
            cell->flags = (cell->flags & ~0xf000) | 0x1000;
            cell++;
        }
        if (mode == 1) {
            switch (screen->mode) {
            case 0xe:
                func_ov018_021aa9b8((u16 *)0x5000622);
                break;
            case 0xf:
                func_ov018_021aaa3c((u16 *)0x5000622);
                break;
            }
        } else {
            func_020944a4(screen->palette, 0x5000620, 0x20);
        }
        if (screen->mode == 0xc) {
            func_020944a4(screen->palette, 0x5000620, 0x20);
        }
    }
    return n;
}

/* Draw the moving sprite at horizontal offset a2. */
int func_ov018_021aace4(Bank *bank, Sprite **a1, int a2) {
    int pos[2];
    int r = func_0207ec28((int)bank);
    int ret;
    NNS_G2dTickCellAnimation(data_ov018_021ad8a8.animation, 0x1000);
    pos[0] = (a2 + 0x80) << 12;
    pos[1] = 0x60000;
    ret = NNS_G2dMakeCellToOams(*a1, (unsigned short)r, (void *)data_ov018_021ad8a8.animation[11], 0, pos, 0, 0);
    *a1 += ret;
    return ret;
}

/* A touch asks to skip. */
void func_ov018_021aad64(void) {
    Screen *screen = &data_ov018_021ad8a8;
    if (func_02006164() == 0) return;
    screen->flags.skip = 1;
}

/* Button A or B asks to skip. */
void func_ov018_021aad90(void) {
    unsigned short in = data_02104bac.pressed;
    Screen *screen = &data_ov018_021ad8a8;
    if (in & 1) {
        screen->flags.skip = 1;
        return;
    }
    if (in & 2) {
        screen->flags.skip = 1;
    }
}

static inline void rect(Rect *r, int width, int y, int height) {
    r->left = 128 - (width >> 1);
    r->top = y;
    r->right = r->left + width;
    r->bottom = r->top + height;
}

/* Touch input of the two choices. */
void func_ov018_021aaddc(void) {
    Rect boxes[2];
    int x, y;
    Screen *state = &data_ov018_021ad8a8;
    Rect *r;
    int i;

    if (!func_02006164()) return;
    func_0200612c(&x, &y);
    if (!state->flags.side) {
        r = &boxes[0];
        if (state->option == 0)
            rect(r, data_ov018_021ad308[getLanguage()], 78, 20);
        else
            rect(r, data_ov018_021ad2fc[getLanguage()], 80, 17);
        r = &boxes[1];
        if (state->option == 1)
            rect(r, data_ov018_021ad2f0[getLanguage()], 126, 20);
        else
            rect(r, data_ov018_021ad2e4[getLanguage()], 128, 17);
    } else {
        int width = data_ov018_021ad2f0[getLanguage()];
        r = &boxes[1];
        rect(r, width, 78, 20);
        state->option = 1;
        boxes[0].left = -1;
        boxes[0].top = -1;
        boxes[0].right = -1;
        boxes[0].bottom = -1;
    }

    for (i = 0, r = boxes; i < 2; i++, r++) {
        if (x >= r->left && x <= r->right && y >= r->top && y <= r->bottom) {
            if (state->option == i) {
                func_02037208(151, -1, 0, 1);
                state->flags.next = 1;
                state->frames = 0;
                return;
            } else {
                func_02037208(56, -1, 0, 1);
                state->option = i;
                state->frames = 0;
                return;
            }
        }
    }
}

/* Button input of the two choices. */
void func_ov018_021ab054(void) {
    Screen *screen = &data_ov018_021ad8a8;
    unsigned short in;
    unsigned short in2;
    in = data_02104bac.pressed;
    if (in & 1) {
        func_02037208(0x97, -1, 0, 1);
        screen->flags.next = 1;
        screen->frames = 0;
        return;
    }
    if (screen->flags.side) {
        return;
    }
    in2 = data_02104bac.repeat;
    if ((in2 & 0x40) && screen->option > 0) {
        func_02037208(0x38, -1, 0, 1);
        screen->option = screen->option - 1;
        screen->frames = 0;
        return;
    }
    if (!(in2 & 0x80)) {
        return;
    }
    if (screen->option >= 1) {
        return;
    }
    func_02037208(0x38, -1, 0, 1);
    screen->option = screen->option + 1;
    screen->frames = 0;
}

/* Button input of the page. */
void func_ov018_021ab13c(void) {
    Screen *screen = &data_ov018_021ad8a8;
    unsigned short in;
    in = data_02104bac.pressed;
    if (in & 8) {
        func_02037208(0x3a, -1, 0, 1);
        screen->flags.next = 1;
        screen->frames = 0;
        return;
    }
    if (!(in & 2)) {
        return;
    }
    func_02037208(0x42, -1, 0, 1);
    screen->flags.skip = 1;
    screen->frames = 0;
}

/* Set-up: clear the variables, then the video memory, displays and sprites. Returns 1. */
int func_ov018_021ab1c4(void) {
    volatile u32 *display=(volatile u32 *)0x04000000;
    Screen *st = &data_ov018_021ad8a8;
    display[0] &= ~0x1f00;
    display[0x400] &= ~0x1f00;
    Fill32(0,st,sizeof(Screen));
    func_0207deb0(&data_ov018_021ad860, data_02104f1c.f1c, 4);
    func_0200592c();
    func_0208d1e4(0x1ff);
    func_02094504(0,(void *)0x06800000,0xa4000);
    func_0208cc90();
    func_0207e8b8(&data_ov018_021ad8a8.loader);
    func_0202adf8((int)data_ov018_021ad8a8.text);
    data_ov018_021ad8a8.text[0] = getLanguage();
    func_02001a34(0xc);
    NNS_G2dInitImageProxy(data_ov018_021ad884);
    NNS_G2dInitImagePaletteProxy(data_ov018_021ad870);
    *(volatile u16 *)0x04000304 |= 0x8000;
    func_02094504(0x200,(void *)0x07000000,0x400);
    func_02094504(0,(void *)0x05000000,0x400);
    func_0208da2c(1);
    *(volatile u32 *)0x04000000 &= ~0x07000000;
    *(volatile u32 *)0x04000000 &= ~0x38000000;
    func_0208d7ac(0x60);
    func_0208c8cc(1,0,0);
    *(volatile u16 *)0x04000008 = (*(volatile u16 *)0x04000008 & 0x43) | 0x5c80;
    *(volatile u16 *)0x0400000a = (*(volatile u16 *)0x0400000a & 0x43) | 0x5e88;
    *(volatile u16 *)0x0400000e = (*(volatile u16 *)0x0400000e & 0x43) | 0x1b90;
    func_02094504(0x200,(void *)0x07000400,0x400);
    func_02094504(0,(void *)0x05000400,0x400);
    func_0208d138(4);
    func_0208d0bc(8);
    func_0208d030(0x80);
    *(volatile u16 *)0x04001008 = (*(volatile u16 *)0x04001008 & 0x43) | 0x7c90;
    *(volatile u16 *)0x0400100a = (*(volatile u16 *)0x0400100a & 0x43) | 0x3e10;
    *(volatile u16 *)0x0400100e = (*(volatile u16 *)0x0400100e & 0x43) | 0x1f80;
    func_02005bfc(2);
    *(volatile u32 *)0x04001000 = (*(volatile u32 *)0x04001000 & 0xffcfffef) | 0x200010;
    func_0207f420();
    func_0207f138(&data_ov018_021ad8a8.banks[1],0,0x80,1);
    if (func_02008598()==0) {
        st->flags.side=1;
        st->option=1;
    } else {
        st->flags.side=0;
        st->option=0;
    }
    data_021040ac[0].result=0;
    func_02005800(func_ov018_021aa4a0);
    st->mode=0;
    return 1;
}

static inline void startTimer(int frames) {
    data_ov018_021ad8a8.duration = frames;
    data_ov018_021ad8a8.time = frames;
}

/* Start the first fade. */
int func_ov018_021ab48c(void) {
    startTimer(0x1e000);
    func_0208c884(0x400006c, ~0xf);
    func_0208c884(0x400106c, ~0xf);
    func_ov018_021aa5fc(6, 3, 1, 1);
    func_ov018_021aa5fc(7, 8, 1, 1);
    return 1;
}

static inline void setPriority(volatile u16 *reg, int priority) {
    *reg = (*reg & ~3) | priority;
}

/* Fade in; returns 1 at the end. */
int func_ov018_021ab4f4(void) {
    Screen *p = &data_ov018_021ad8a8;
    int v;
    int t;
    if (data_ov018_021ad8a8.time == data_ov018_021ad8a8.duration) {
        if (func_02037b34() == -1) {
            func_020379f8(0);
            func_020373cc(0x30, 1, 0, -1);
        }
        ((DisplayControl *)0x04000000)->mode = 8;
        ((DisplayControl *)0x04001000)->mode = 8;
        setPriority((volatile u16 *)0x04000008, 0);
        setPriority((volatile u16 *)0x0400000a, 1);
        setPriority((volatile u16 *)0x0400000c, 2);
        setPriority((volatile u16 *)0x0400000e, 3);
        setPriority((volatile u16 *)0x04001008, 0);
        setPriority((volatile u16 *)0x0400100a, 1);
        setPriority((volatile u16 *)0x0400100c, 2);
        setPriority((volatile u16 *)0x0400100e, 3);
        func_0208c940();
        *(unsigned int *)0x04001000 |= 0x10000;
    }
    t = p->time - 0x1000;
    p->time = t;
    if (t < 0) p->time = 0;
    v = -(p->time << 4) / p->duration;
    func_0208c884(0x0400006c, v);
    func_0208c884(0x0400106c, v);
    if (p->time != 0) return 0;
    func_0208c884(0x0400006c, 0);
    func_0208c884(0x0400106c, 0);
    startTimer(0x3c000);
    p->mode = 1;
    return 1;
}

#define D0 ((volatile u32 *)0x04000000)
#define D1 ((volatile u32 *)0x04001000)
#define B0 ((volatile u16 *)0x04000050)
#define B1 ((volatile u16 *)0x04001050)

static inline void showLayers(volatile u32 *display, int mask) {
    u32 layers = (*display & 0x1f00) >> 8;
    *display = (*display & ~0x1f00) | ((layers | mask) << 8);
}

/* The per-frame step: run the current mode, draw, read input, go to the next mode. Returns 1 at the end. */
int func_ov018_021ab694(void) {
    Screen *base=&data_ov018_021ad8a8;
    int ret=0;
    int i;
    Bank *p=data_ov018_021ad8a8.banks;
    Sprite *ptr[2];
    int count[2]={0,0};
    int x,y;
    int a,b,c;    /* c also holds text pointers: a variable of their own does not match */
    u16 *tile;
    data_ov018_021ad8a8.frames+=0x1000;
    for(i=0;i<2;p++,i++) {func_0207ed94(&p->cell);func_0207ec68(&p->cell);}
    ptr[0]=base->banks[0].sprites; ptr[1]=base->banks[1].sprites;
    switch(base->mode) {
    case 1:
        *B0=0; *B1=0;
        func_ov018_021aa5fc(0,0,0,0); base->offsets[0][0]=0x100; base->offsets[0][1]=0; base->flags.next=1; break;
    case 2:
        base->time-=0x1000; if(base->time<=0) base->flags.next=1; break;
    case 3:
        if(base->time==base->duration) showLayers(D0,1);
        base->time-=0x1000; base->offsets[0][0]=(base->time<<8) / base->duration; base->offsets[0][1]=0;
        if(base->time<=0) {
            func_ov018_021aa880(1,2,0,0);
            func_ov018_021aa920(1,(int *)&base->tiles,(int *)&base->cells,(int)&base->archive,(int)&base->layout);
            NNS_G2dInitCellAnimation(base->animation,(void *)NNS_G2dGetAnimSequenceByIdx(base->archive,0),(int)base->layout);
            NNS_G2dSetCellAnimationSpeed(base->animation,0x1000); base->animation[2]=1; base->flags.next=1;
        } break;
    case 5:
        if(base->time==base->duration) {func_02037208(0xc8,-1,0,1);showLayers(D1,0x10);}
        count[1]+=func_ov018_021aace4(&base->banks[1],ptr+1,0);
        base->time-=0x1000;
        if(base->time<=0) {func_ov018_021aa5fc(1,5,1,0);base->offsets[4][0]=0x100;base->offsets[4][1]=0;base->flags.next=1;} break;
    case 6:
        if(base->time==base->duration) showLayers(D1,1);
        base->time-=0x1000; base->offsets[4][0]=0x200-(base->time<<8) / base->duration; base->offsets[4][1]=0;
        count[1]+=func_ov018_021aace4(&base->banks[1],ptr+1,0);
        if(base->time<=0) base->flags.next=1; break;
    case 7:
        if(base->time==base->duration) func_02037208(0xc9,-1,0,1);
        base->time-=0x1000; a=(base->time<<4) / base->duration;
        func_0208e2f4(B0,1,a);func_0208e2f4(B1,0x11,a);
        count[1]+=func_ov018_021aace4(&base->banks[1],ptr+1,0);
        if(base->time<=0) {func_0208e2f4(B0,1,0);func_0208e2f4(B1,0x11,0);base->flags.next=1;} break;
    case 4:
        base->time-=0x1000; count[1]+=func_ov018_021aace4(&base->banks[1],ptr+1,0);
        if(base->time<=0) base->flags.next=1; break;
    case 8:
        base->time-=0x1000;base->offsets[0][0]=(base->time<<8) / base->duration-0x100;base->offsets[0][1]=0;
        a=0x100-(base->time<<8) / base->duration; base->offsets[4][0]=a;base->offsets[4][1]=0;
        count[1]+=func_ov018_021aace4(&base->banks[1],ptr+1,-a);
        /* The original computes the layers of D0 from D1 here. */
        if(base->time<=0) {{ u32 layer=(*D1 & 0x1f00)>>8; *D0=(*D0 & ~0x1f00)|((layer & ~1)<<8); }{ u32 layer=(*D1 & 0x1f00)>>8; *D1=(*D1 & ~0x1f00)|((layer & ~0x11)<<8); }base->flags.next=1;}break;
    case 9:
        base->time-=0x1000;
        switch(base->time>>12) {
        case 5:func_ov018_021aa5fc(2,0,0,0);base->offsets[0][0]=0x100;base->offsets[0][1]=0;break;
        case 4:func_ov018_021aa5fc(3,1,0,0);base->offsets[1][0]=0x100;base->offsets[1][1]=0;break;
        case 3:func_ov018_021aa794(5,6,0);base->offsets[5][0]=0;base->offsets[5][1]=0;break;
        case 2:
            NNS_G2dInitImageProxy(data_ov018_021ad884);NNS_G2dInitImagePaletteProxy(data_ov018_021ad870);
            func_ov018_021aa880(0,2,0,0);
            func_020944a4((void *)0x05000600,0x05000620,0x20);
            func_020944a4((void *)0x05000600,(int)base->palette,0x20);
        case 1:
            func_ov018_021aa978(&base->tiles,&base->cells);
            func_ov018_021aa920(0,(int *)&base->tiles,(int *)&base->cells,(int)&base->archive,(int)&base->layout);
            for(i=0;i<4;i++) base->entries[i/2][i%2]=NNS_G2dGetCellDataByIdx(base->layout,(u16)i);
            break;
        }
        if(base->time<=0) base->flags.next=1; break;
    case 10:
        if(base->time==base->duration) showLayers(D0,3);
        base->time-=0x1000;base->offsets[0][0]=(base->time<<8) / base->duration;base->offsets[0][1]=0;
        base->offsets[1][0]=0x200-(base->time<<8) / base->duration;base->offsets[1][1]=0;
        if(base->time<=0) base->flags.next=1;break;
    case 11:
        func_0208e2f4(B0,3,(base->time<<4) / base->duration);
        if(base->time==base->duration) {func_02037208(0xca,-1,0,1);func_ov018_021aa5fc(4,0,0,0);base->offsets[0][0]=0;base->offsets[0][1]=0;}
        base->time-=0x1000;
        if(base->time<=0) {func_0208e2f4(B0,1,0);func_0208e2f4(B1,0x11,0);base->flags.next=1;}break;
    case 12:
        a=(base->time<<4) / base->duration;func_0208e2f4(B0,0xb,a);func_0208e2f4(B1,0x1b,a);
        if(base->time==base->duration) {
            func_ov018_021aa794(5,6,0);func_ov018_021aa5fc(4,0,0,0);
            base->offsets[0][0]=0;base->offsets[0][1]=0;base->offsets[4][0]=0;base->offsets[4][1]=0;base->offsets[5][0]=0;base->offsets[5][1]=0;
            NNS_G2dInitImageProxy(data_ov018_021ad884);NNS_G2dInitImagePaletteProxy(data_ov018_021ad870);
            func_ov018_021aa880(0,2,0,0);func_020944a4((void *)0x05000600,0x05000620,0x20);func_020944a4((void *)0x05000600,(int)base->palette,0x20);
            func_ov018_021aa978(&base->tiles,&base->cells);
            func_ov018_021aa920(0,(int *)&base->tiles,(int *)&base->cells,(int)&base->archive,(int)&base->layout);
            for(i=0;i<4;i++) base->entries[i/2][i%2]=NNS_G2dGetCellDataByIdx(base->layout,(u16)i);
            *D0=(*D0 & ~0x1f00)|0x900;*D1=(*D1 & ~0x1f00)|0x1a00;
        }
        base->time-=0x1000;count[1]+=func_ov018_021aaaf0(&base->banks[1],ptr+1);count[1]+=func_ov018_021aabd8(&base->banks[1],ptr+1);
        if(base->time<=0) {func_0208e2f4(B0,9,0);func_0208e2f4(B1,0x13,0);base->flags.next=1;}break;
    case 13:
        base->time-=0x1000;*D0=(*D0 & ~0x1f00)|0x900;
        if(base->time<=0) {func_0208e2f4(B0,0,0);func_0208e2f4(B1,0,0);showLayers(D1,0x12);base->time=0;base->duration=0;base->flags.next=1;}break;
    case 14:
        count[1]+=func_ov018_021aaaf0(&base->banks[1],ptr+1);count[1]+=func_ov018_021aabd8(&base->banks[1],ptr+1);break;
    case 15:
        count[1]+=func_ov018_021aaaf0(&base->banks[1],ptr+1);count[1]+=func_ov018_021aabd8(&base->banks[1],ptr+1);
        base->time-=0x1000;if(base->time<=0) {base->time=0;base->duration=0;base->flags.next=1;}break;
    case 16:
        base->time-=0x1000;
        if(base->time>=(base->duration>>1)) {
            a=((base->duration-base->time)<<4) / (base->duration>>1);
            count[1]+=func_ov018_021aaaf0(&base->banks[1],ptr+1);count[1]+=func_ov018_021aabd8(&base->banks[1],ptr+1);
            func_0208e318((int *)B0,0x11,8,0x10-a,a);func_0208e318((int *)B1,0x11,8,0x10-a,a);
        } else {
            a=(base->time<<3) / (base->duration>>1)-8;*D0=(*D0 & ~0x1f00)|0x800;*D1=(*D1 & ~0x1f00)|0x800;
            func_0208e2f4(B0,8,a);func_0208e2f4(B1,8,a);
        }
        if(base->time<=0) {
            a=func_0208df60();b=func_0208e220();Fill32(0,(void *)a,0x8000);
            *(volatile u16 *)0x04000008=(*(volatile u16 *)0x04000008&0x43)|0x1c00;
            func_02001d0c(&data_02102c90,0x1e,0x18);func_02001d68(getLanguage());
            func_02001c98(0xf,1);c=(int)func_0202c0c0(0x323);
            func_02005088(&data_02102c90,(char *)c,a+0x20,(0xf0-func_020054a4((char *)c,0xe))>>1,4,0xe);
            func_02001c98(0xe,1);c=(int)func_0202c0c0(0x322);func_02004f58(&data_02102c90,(char *)c,a+0x20,1,0x21,0xc);
            func_02001e40(&data_02102c90,&x,&y);a=((0xc0-y)>>1)/8;Fill32(0,(void *)b,a<<6);
            tile=(u16 *)b + a*32;c=1;
            for(y=a;y<a+4;y++) { *tile++=0xf000;for(x=1;x<0x1f;x++) *tile++=c++|0xf000;*tile++=0xf000; }
            for(y=a+4;y<0x18;y++) { *tile++=0xf000;for(x=1;x<0x1f;x++) *tile++=c++|0xe000;*tile++=0xe000; }
            func_02001bc8((u16 *)0x050001c0,0x7fff,0x421);func_02001bc8((u16 *)0x050001e0,0x3ff,0x1f);
            base->time=0;base->duration=0;base->flags.next=1;
        }break;
    case 17:*D0=(*D0 & ~0x1f00)|0x900;break;
    case 18:
        base->time-=0x1000;a=-(base->time<<3) / base->duration;*D0=(*D0 & ~0x1f00)|0x800;*D1=(*D1 & ~0x1f00)|0x800;
        func_0208e2f4(B0,8,a);func_0208e2f4(B1,8,a);
        if(base->time<=0) {
            *(volatile u16 *)0x04000008=(*(volatile u16 *)0x04000008&0x43)|0x1c80;
            func_ov018_021aa5fc(4,0,0,0);base->time=0;base->duration=0;base->flags.next=1;
        }break;
    case 19:
        if(base->time==0) {
            int chars=func_0208df60();u16 *map=(u16 *)func_0208e220();Fill32(0,map,0x800);Fill32(0,(void *)chars,0x8000);
            func_02001d0c(&data_02102c90,0x20,0x18);func_02001d68(getLanguage());func_02001c98(0xe,1);
            c=(int)func_0202c0c0(0x2d);i=func_020054a4((char *)c,0xe);if(i<0x100) i=(0x100-i)>>1;else i=8;
            func_02004f58(&data_02102c90,(char *)c,chars+0x20,i,0x5a,0xe);
            int column, row, index=1;
            for(row=0;row<24;row++) for(column=0;column<32;column++) { *map++=index|0xe000; index++; }
            func_02008548();
        }base->time++;base->flags.next=1;break;
    }
    for(i=0;i<2;i++) {
        if(count[i]>0) func_0207f05c(&base->banks[i].cell,base->banks[i].sprites,(u16)count[i]);
    }
    switch(base->mode) {case 2:case 3:case 4:case 5:case 6:case 7:case 8:case 9:case 10:case 11:func_ov018_021aad64();break;case 14:func_ov018_021aaddc();break;}
    if(func_02006194()==0) switch(base->mode) {case 2:case 3:case 4:case 5:case 6:case 7:case 8:case 9:case 10:case 11:func_ov018_021aad90();break;case 14:func_ov018_021ab054();break;case 17:func_ov018_021ab13c();break;}
    if(base->flags.skip==1) {
        base->flags.skip=0;
        switch(base->mode) {
        case 2:case 3:case 4:case 5:case 6:case 7:case 8:case 9:case 10:case 11:startTimer(0x3c000);base->mode=12;base->flags.next=0;break;
        case 17:startTimer(0x1e000);base->mode=18;break;
        }
    }
    if(base->flags.next==1) {
        base->flags.next=0;
        switch(base->mode) {
        case 1:startTimer(0x1e000);base->mode=2;break;
        case 2:startTimer(0x1e000);base->mode=3;break;
        case 3:startTimer(0x3c000);base->mode=5;break;
        case 5:startTimer(0x1e000);base->mode=6;break;
        case 6:startTimer(0x3c000);base->mode=7;break;
        case 7:startTimer(0x5a000);base->mode=4;break;
        case 4:startTimer(0x1e000);base->mode=8;break;
        case 8:startTimer(0x5a000);base->mode=9;break;
        case 9:startTimer(0x3c000);base->mode=10;break;
        case 10:startTimer(0x5a000);base->mode=11;break;
        case 11:startTimer(0x5a000);base->mode=13;break;
        case 12:startTimer(0x5a000);base->mode=14;break;
        case 13:base->mode=14;break;
        case 14:startTimer(0x3c000);base->mode=15;break;
        case 15:
            if(base->option==0) {
                data_021040ac[0].result=1;func_02036590(0x08f00000,0x1e);func_02036590(0x08f00003,0x1e);startTimer(0x1e000);base->mode=20;ret=1;
            } else if(base->flags.side==1) {
                data_021040ac[0].result=2;func_02036590(0x08f00000,0x1e);func_02036590(0x08f00003,0x1e);startTimer(0x1e000);base->mode=20;ret=1;
            } else {startTimer(0x3c000);base->mode=16;}break;
        case 16:func_02036590(0x08f00000,0);func_02036590(0x08f00003,0);func_02037208(0x36,-1,0,1);base->mode=17;break;
        case 17:data_021040ac[0].result=2;startTimer(0);base->mode=19;break;
        case 19:startTimer(0x1e000);base->mode=20;ret=1;break;
        case 18:
            base->option=0;startTimer(0x1e000);
            if(func_02037b34()==-1) {func_020379f8(0);func_020373cc(0x30,1,0,-1);}base->mode=13;break;
        }
    } else if(base->mode==14) {
        if(func_02037b34()==-1) {func_02036590(0x08f00000,0);func_02036590(0x08f00003,0);startTimer(0x1e000);base->mode=20;ret=1;}
    }
    return ret;
}
#undef D0
#undef D1
#undef B0
#undef B1

/* Fade out; returns 1 at the end. */
int func_ov018_021accc8(void) {
    Screen *screen = &data_ov018_021ad8a8;
    int t;
    int v;

    t = data_ov018_021ad8a8.time - 0x1000;
    data_ov018_021ad8a8.time = t;
    if (t < 0) {
        screen->time = 0;
    }
    v = -0x10 - -(screen->time << 4) / screen->duration;
    func_0208c884(0x400006c, v);
    func_0208c884(0x400106c, v);
    if (screen->time != 0) {
        return 0;
    }
    screen->time = 0;
    screen->duration = 0;
    screen->mode = 0xe;
    func_0208c884(0x400006c, -0x10);
    func_0208c884(0x400106c, -0x10);
    *(int *)0x4000000 &= ~0x1f00;
    *(int *)0x4001000 &= ~0x1f00;
    startTimer(0);
    return 1;
}

/* Clean up and store the result. Returns 1. */
int func_ov018_021acda0(void) {
    Screen *screen = &data_ov018_021ad8a8;
    int state;
    func_ov018_021aa978(&data_ov018_021ad8a8.tiles, &data_ov018_021ad8a8.cells);
    state = data_021040ac[0].result;
    if (state == 2) {
        if (screen->flags.side == 1) {
            func_02008548();
        }
    } else if (state == 1) {
        func_020085e4();
    }
    func_020058b4();
    func_020379f8(1);
    return 1;
}
