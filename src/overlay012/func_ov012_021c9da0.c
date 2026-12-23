/* The menu of overlay 012: its state, set-up, one frame, input, drawing and clean-up.
 * The original reaches the members of the state through data_ov012_021cc6a0, the variable before it.
 * mwccarm does that only in the file that defines both, so these functions belong together. */
#include "game/ov012_state.h"

typedef unsigned short u16;
typedef struct { int x, y, z; } Vec;
typedef struct { Vec row[4]; } VecTable;
typedef struct { const char *entry[6]; } NameTable;
typedef struct { const char *entry[5][8]; } ChoiceTable;
typedef struct { int unk0, unk4, unk8, unkc; } Req;
typedef struct { Req r[3]; } Requests;
typedef struct { unsigned char p[6]; } Indices;
typedef struct { Ov012Pair p[6]; } Positions;
typedef struct { unsigned char map[6][4]; } Nav;
typedef struct { short x, y, w, h; } Area;
typedef struct { Area header; Area entries[4]; } AreaTable;
typedef struct { signed type:8; signed first:8; signed second:8; signed :8; } Message;
typedef struct { unsigned long long state, multiplier, increment; } Random;
typedef struct { char pad0[0x54]; u16 keys; } Pad;
typedef struct { char pad0[0x140]; u32 flags; } Global;
typedef struct { u32 pad:9, mode:2, bit11:1, unused12:12, bit24:1, unused25:7; } SysFlags;
typedef struct { char pad0[4]; u32 language:3, unused:29; } Save;
typedef struct {
    char pad0[0x38];
    int frame, selection, choice, pad44, resume;
    char pad4c[0xb30];
    int music, lastMusic;
} Shared;
typedef struct {
    void *picture;
    int unk4, x, y;
    u16 z, unk12;
    u16 kind:4, enabled:1, unused14:11;
    u16 unused16:14, flag16:1, top16:1;
    u32 a:7, b:7, mode:3, unused18:15;
    u32 width:8, height:8, unused1c:16;
    int unk20;
    u16 u:8, v:8;
    u16 w:8, h:8;
} Sprite;

extern void func_020018d4(int);
extern void func_02005800(int);
extern void func_020058b4(void);
extern void func_0200592c(void);
extern void func_02005bfc(int flags);
extern void func_02005c60(int);
extern void func_02005ca0(int which);
extern void func_02005e20(int which);
extern void func_02006110(int *x, int *y);
extern unsigned int func_0200617c(void);
extern unsigned int func_02006194(void);
extern void *func_02006c0c(const void *name, int align, int flags);
extern int func_0200a3b8(void);
extern int func_0200a40c(void);
/* The C forwarder is typed void, but its original returns the forwarded r0. */
extern int func_020139b4(void);
extern int func_02018b48(void);
extern int *func_02018b94(void);
extern unsigned int func_02019124(void);
extern void func_0201b7fc(void);
extern int func_0201be64(void);
extern int func_0201be98(void);
extern int func_0201bf4c(void);
extern void func_0201c198(int value);
extern void func_0201c6a0(void);
extern int func_0201d47c(Sprite *sprite);
extern void func_0201d5c0(int, int);
extern unsigned char *func_0201d710(void *self);
extern int func_0201e5b8(Sprite *sprite);
extern void func_0201e7e0(void);
extern void func_0201e7ec(void *p, int value);
extern void func_0201e800(void *p, int lo16);
extern void func_0201e964(int a, int b, void *c, int d, int s0, int s1, int s2, int s3, int s4, int s5, int s6, int s7);
extern void func_0201ef3c(void *file, void *sprites, Ov012Size *size);
extern void func_0201ef90(void *files, int *palettes, void *sprites, int, int, int, Req *, int, int, Ov012Size *size);
extern int func_0202adf8(int a0);
extern void func_0202c070(int language);
extern char *func_0202c0c0(int id);
extern void func_0202c1ac(void);
extern int func_02037208(int, int, int, int);
extern int func_020373cc(int, int, int, int);
extern void func_0207deb0(Ov012Heap *heap, int a, int b);
extern void func_0207e124(unsigned int slots, int callbacks);
extern void func_0207e370(int size, int flag);
extern void func_0207fd28(void *p, int value);
extern void func_0208232c(void);
extern void func_0208c8b0(unsigned int v);
extern void func_0208c8cc(u32 a, u32 b, u32 c);
extern void func_0208c940(void);
extern int func_0208cc90(void);
extern void func_0208cfa4(u16 v);
extern void func_0208d030(u16 v);
extern void func_0208d0bc(u16 v);
extern void func_0208d138(u16 v);
extern void func_0208d1e4(int);
extern void func_0208d6f4(u16 v);
extern void func_0208d7ac(u16 v);
extern void func_0208d8c0(u16 v);
extern void func_0208da2c(u16 v);
extern void func_0208e5ec(int, int, short, int, int);
extern void func_0208e7ac(void);
extern void func_02094504(int value, void *dst, int size);
extern void Fill32(int value, void *dst, int size);
extern char *GetSystemWork(void);
extern int OS_SPrintf(char *buffer, const char *format, ...);
extern void Task_Invoke(void *p);
extern void Task_InvokeLocked(void *p);

extern void func_ov000_021aa4a0(int x);
extern void func_ov000_021aa4b4(int v);
extern void func_ov000_021aa4c4(int, int);
extern void func_ov000_021aa898(int, int, int);
extern void func_ov000_021aa9cc(int, int, int);
extern void func_ov000_021aaa20(Vec a, Vec b);
extern void func_ov000_021aae54(void);
extern void func_ov000_021aae70(void);
extern void func_ov000_021aaec4(void *);
extern void func_ov000_021ab21c(void);
extern void func_ov000_021ab4bc(int idx, int val);
extern void func_ov000_021ab4ec(int, int);
extern void func_ov000_021ab520(int, int);
extern void func_ov000_021ab5ac(int, int);
extern int func_ov000_021ab6cc(void);
extern void func_ov000_021ab6ec(int, int);
extern void func_ov000_021ab8b4(int);
extern void func_ov000_021ab8f8(void);
extern void func_ov000_021ac478(Ov012Button *button, unsigned x, unsigned y, unsigned a, unsigned b);
extern void func_ov000_021ac508(Ov012Button *button, int, int);
extern void func_ov000_021ac530(Ov012Button *button, int);
extern void func_ov000_021ac538(Ov012Button *button, unsigned);
extern void func_ov000_021ac560(Ov012Button *button, unsigned);
extern void func_ov000_021ac578(Ov012Button *button);
extern void func_ov000_021ac72c(Ov012Button *button);
extern unsigned int func_ov000_021ac760(Ov012Button *button);
extern int func_ov000_021ac7a8(Ov012Button *button);
extern void func_ov000_021ace84(unsigned);
extern void func_ov000_021acebc(void);
extern int func_ov000_021ad3e8(void);
extern void func_ov000_021adb70(void);
extern int func_ov000_021adb9c(void);
extern int func_ov000_021adbdc(void);
extern void func_ov000_021adc30(unsigned);
extern int func_ov000_021add24(char *str, int, int);
extern void func_ov000_021add44(char *text, int);
extern char *func_ov000_021adf18(char *str, int n, char *out);
extern void func_ov000_021ae394(unsigned int index, int a, int b, unsigned int mode);
extern void func_ov000_021ae42c(unsigned int value);
extern int func_ov000_021ae48c(void);
extern unsigned func_ov000_021ae4ac(void);
extern unsigned func_ov000_021ae4c4(void);
extern void func_ov000_021aed18(unsigned int v);
extern void func_ov000_021af338(unsigned);
extern void func_ov000_021af368(int);
extern void func_ov000_021af3d0(unsigned);
extern void func_ov000_021af4bc(void);
extern void func_ov000_021af4d8(int, int, int);
extern void func_ov000_021af560(int, int, int);
extern void func_ov000_021b1200(void);
extern void func_ov000_021b12a4(int);
extern void func_ov000_021b13b8(const char *path);
extern int func_ov000_021b142c(void);
extern void func_ov000_021b1ab4(void);
extern int func_ov000_021b1e40(char *text);
extern void func_ov000_021b282c(int);
extern void func_ov000_021b3744(void *out);
extern void func_ov000_021b3754(Ov012Path *path, Vec point, int duration);
extern void func_ov000_021b3774(Ov012Path *path, int mode);
extern void func_ov000_021b37f8(Vec *out, const Ov012Path *path, int t);
extern void func_ov000_021b3810(Ov012Path *path);

extern void func_ov012_021c9d60(void *);
extern void func_ov012_021c9d8c(void);
void func_ov012_021ca2a0(void);
void func_ov012_021ca450(void);
void func_ov012_021ca814(int mode);
void func_ov012_021caea8(int idx, int a1, int a2, int a3, void *a4, int a5);
Ov012Button *func_ov012_021caf44(void);

extern char data_02104f1c[];
extern Shared data_021040ac;
extern Pad data_02104bac;
extern Save data_02104f4c;
extern Random data_02102c64;
extern Global data_ov000_021c73e4;
extern const AreaTable data_ov000_021b56b4[];
extern unsigned char data_ov012_021cc06c[][2];
extern u16 data_ov012_021cc078[][2];
extern int data_ov012_021cc07c[];
extern u16 data_ov012_021cc080[][2];
extern Positions data_ov012_021cc0a4;
extern Req data_ov012_021cc0b0;
extern NameTable data_ov012_021cc0d8;
extern NameTable data_ov012_021cc0f0;
extern Nav data_ov012_021cc108;
extern const Message data_ov012_021cc120[];
extern NameTable data_ov012_021cc138;
extern const VecTable data_ov012_021cc150;
extern Requests data_ov012_021cc180;
extern ChoiceTable data_ov012_021cc1e8;
extern char data_ov012_021cc60c[], data_ov012_021cc628[], data_ov012_021cc640[], data_ov012_021cc658[], data_ov012_021cc674[];

int data_ov012_021cc6a0[15] = {0};
Ov012State data_ov012_021cc6dc = {0};

static inline Vec pathPoint(const Ov012Path *path, int t) {
    Vec point;
    func_ov000_021b37f8(&point, path, t);
    return point;
}

int func_ov012_021c9da0(u16 *p) {
    Vec position;
    position = pathPoint(data_ov012_021cc6dc.route, 0x1000 - *p);
    Vec origin = {0, 0, 0};
    func_ov000_021aaa20(origin, position);
    --*p;
    return 1;
}

void func_ov012_021c9e1c(void) {
    Ov012State *state = &data_ov012_021cc6dc;
    VecTable table;
    Vec v;
    unsigned j;
    int i, offset;
    func_ov000_021aa4b4((int)data_ov012_021cc6dc.view);
    func_ov000_021aa4c4(0,0);
    func_ov000_021aa898(0,0,0xa000);
    func_ov000_021aa9cc(0,0,0);
    table = data_ov012_021cc150;
    func_ov000_021b3744(&data_ov012_021cc6dc.route);
    for(i=0,offset=0;i<8;i++,offset+=0x1000) {
        for(j=0;j<4;j++) {
            v=table.row[j];
            v.y+=offset;
            func_ov000_021b3754(state->route,v,0x1000);
        }
    }
    func_ov000_021b3774(state->route,1);
    func_ov000_021aa4a0((int)func_ov012_021c9da0);
    func_ov000_021aa4b4((int)state->view2);
    func_ov000_021aa4c4(0,1);
    func_ov000_021aa898(0,0,0xa000);
    func_ov000_021aa9cc(0,0,0);
}

/* Set up the overlay: clear its state, video memory, palettes and sprites, then set the display
 * registers and the 3D heap. */
int func_ov012_021c9f48(void) {
    Fill32(0,&data_ov012_021cc6dc,sizeof(Ov012State));
    func_0200592c();
    func_0208d1e4(0x1ff);
    func_02094504(0,(void *)0x6800000,0xa4000);
    func_0208cc90();
    func_02094504(0xc0,(void *)0x7000000,0x400);
    func_02094504(0,(void *)0x5000000,0x400);
    func_ov000_021ab21c();
    func_0208e7ac();
    func_0208da2c(1);
    func_0208d7ac(0x40);
    func_0208d8c0(2);
    func_0208d6f4(0x20);
    func_0208c8cc(1,0,0);
    func_ov000_021ab4bc(0,0x12);
    *(volatile u16 *)0x4000060 &= 0xffffcffd;
    *(volatile u16 *)0x4000060 = (*(volatile u16 *)0x4000060 & ~0x3000) | 0x10;
    *(volatile u16 *)0x4000060 &= 0xcffb;
    *(volatile u16 *)0x4000060 = (*(volatile u16 *)0x4000060 & ~0x3000) | 8;
    *(volatile u32 *)0x4000540 = 2;
    func_0208e5ec(0,0x1f,0x7fff,0x3f,0);
    *(volatile u32 *)0x4000580 = 0xbfff0000;
    func_0207deb0(&data_ov012_021cc6dc.heap,*(int *)(data_02104f1c+0x1c),4);
    func_0207e124(2,1);
    func_0207e370(0x10000,1);
    func_0208d138(4);
    func_0208d0bc(8);
    func_0208d030(0x80);
    func_0208cfa4(0x100);
    func_0208c8b0(0);
    func_ov000_021ab4bc(1,0x11);
    *(volatile u16 *)0x4000304 &= ~0x8000;
    *(volatile u32 *)0x4000000 = (*(volatile u32 *)0x4000000 & 0xffcfffef) | 0x200010;
    *(volatile u32 *)0x4001000 = (*(volatile u32 *)0x4001000 & 0xffcfffef) | 0x200010;
    func_0201d5c0(4,2);
    func_0201d5c0(9,2);
    func_ov000_021af4bc();
    func_0202adf8((int)data_ov012_021cc6a0);
    func_ov000_021aae54();
    func_02005bfc(1);
    func_02005bfc(2);
    func_0208232c();
    data_ov012_021cc6dc.shown = 0xff;
    data_ov012_021cc6dc.x=0;
    data_ov012_021cc6dc.y=0;
    return 1;
}

void func_ov012_021ca18c(void) {
    Ov012State *state = &data_ov012_021cc6dc;
    Positions positions = data_ov012_021cc0a4;
    /* Six bytes inside data_ov012_021cc080.c, reached from the first constant as the original does. */
    Indices indices = *(Indices *)((char *)data_ov012_021cc06c + 0x24);
    int coords[2];
    int slot = data_ov012_021cc6dc.selection;
    int index = slot - 1;
    if (slot == 0) return;

    if (state->active == 0) return;
    if (state->active < 255) state->active++;
    coords[0] = positions.p[index].x << 12;
    coords[1] = positions.p[index].y << 12;
    func_ov012_021caea8(indices.p[index], -1, 0, 16, coords, 0);
}

/* Load the picture of the lower screen: the map (mode 0) or the choices of one map entry (mode 1). */
void func_ov012_021ca2a0(void) {
    Ov012State *state = &data_ov012_021cc6dc;
    NameTable names = data_ov012_021cc0d8;
    const char *name;
    if (data_ov012_021cc6dc.task != 0)
        Task_InvokeLocked(state->task);
    switch (state->mode) {
    case 0:
        name = names.entry[0];
        break;
    case 1:
        name = names.entry[state->selection];
        break;
    }
    state->task = func_02006c0c(name, 4, 0);
    state->tiles = func_0201d710(state->task);
}

void func_ov012_021ca340(void) {
    Ov012State *state = &data_ov012_021cc6dc;
    if (data_ov012_021cc6dc.task == 0) return;
    Task_InvokeLocked(state->task);
}

/* The colour number of one pixel of that picture. */
int func_ov012_021ca36c(int x, int y) {
    Ov012State *state = &data_ov012_021cc6dc;
    int row = y >> 3;
    int col = x & 7;
    int subrow = y & 7;
    int nib = col & 1;
    switch (data_ov012_021cc6dc.mode) {
    case 0: {
        int offset = (subrow << 2) + (col >> 1);
        unsigned char *tile = state->tiles + (((x >> 3) + (row << 5)) << 5);
        int value = tile[offset];
        return (value >> (nib << 2)) & 15;
    }
    case 1: {
        unsigned char *tile = state->tiles + (((x >> 3) + (row << 6)) << 6) + (subrow << 3);
        return tile[col] & 15;
    }
    default:
        return 0;
    }
}

void func_ov012_021ca3fc(int show) {
    Ov012State *state = &data_ov012_021cc6dc;
    if (show != 0) {
        int page = func_020139b4();
        func_ov000_021af560(state->selection, 0x10, page);
    } else {
        int page = func_020139b4();
        func_ov000_021af4d8(state->selection, 0x10, page);
    }
}

void func_ov012_021ca450(void) {
    Ov012State *state = &data_ov012_021cc6dc;
    int sel;
    int x, y;
    if ((func_02006194() && !func_ov012_021caf44()) ||
        (data_02104bac.keys & 0xf0) ||
        state->redraw) {
        func_02006110(&x, &y);
        x = (state->x >> 12) + x;
        y = (state->y >> 12) + y;
        if ((data_02104bac.keys & 0xf0) ||
            state->redraw) {
            sel = state->selection;
        } else {
            sel = func_ov012_021ca36c(x, y);
            switch (state->mode) {
            case 0: state->selection = sel; break;
            case 1: state->choice = sel; break;
            }
        }
        if (state->shown != sel) {
            NameTable names = data_ov012_021cc0f0;
            /* Rows for selections 1 to 5; choices.entry[state->selection - 1] does not match below. */
            ChoiceTable choices = data_ov012_021cc1e8;
            state->shown = sel;
            func_ov000_021ab4ec(0, 1);
            state->unk160 = 0;
            if (sel != 0) {
                switch (state->mode) {
                case 0:
                    *(volatile unsigned short *)0x04000008 = (*(volatile unsigned short *)0x04000008 & 0x43) | 0x3f84;
                    state->picture = func_02006c0c(names.entry[sel-1], 4, 0);
                    break;
                case 1:
                    *(volatile unsigned short *)0x04000008 = (*(volatile unsigned short *)0x04000008 & 0x43) | 0xe004;
                    state->picture = func_02006c0c((choices.entry - 1)[state->selection][sel-1], 4, 0);
                    break;
                }
                if (func_ov000_021b142c())
                    func_ov000_021add44(func_0202c0c0(state->selection + 0x516), 0);
            }
            if (state->redraw == 2)
                func_ov000_021af560(sel, 0x10, func_020139b4());
            else
                func_ov012_021ca3fc(0);
        }
    }
    state->redraw = 0;
}

void func_ov012_021ca6dc(void) {
    Ov012State *state = &data_ov012_021cc6dc;
    Sprite sprite;
    if (data_ov012_021cc6dc.picture == 0) return;
    func_0201d47c(&sprite);
    sprite.kind = 0;
    sprite.picture = state->picture;
    sprite.x = 0;
    sprite.y = 0;
    sprite.z = 0x200;
    sprite.enabled = 1;
    sprite.a = 0;
    sprite.b = 0;
    sprite.mode = 2;
    if (state->mode == 1) {
        sprite.kind = 0;
        sprite.height = 0x40;
        sprite.u = 0;
        sprite.w = 0x40;
        sprite.width = 0x40;
        sprite.v = 0;
        sprite.h = 0x40;
        sprite.flag16 = 1;
        sprite.enabled = 0;
        sprite.z = 0;
    }
    func_0201e5b8(&sprite);
    Task_Invoke(sprite.picture);
    state->picture = 0;
    func_ov000_021ab4bc(0, 1);
    func_0208c8cc(1, 0, 0);
}

void func_ov012_021ca814(int mode) {
    Sprite sprite;
    NameTable table;
    char buf[0x20];
    Ov012State *state = &data_ov012_021cc6dc;
    int page = func_020139b4();
    table=data_ov012_021cc138;
    func_0201d47c(&sprite);
    sprite.kind=1;
    sprite.a=0;
    sprite.b=0;
    sprite.width=0x40;
    sprite.height=0x40;
    sprite.mode=3;
    sprite.x=0;
    sprite.y=0;
    sprite.z=0;
    sprite.enabled=1;
    if (mode != 0) {
        if (mode == 1) {
            sprite.picture=func_02006c0c(table.entry[state->selection],4,0);
            sprite.u=0;
            sprite.w=0x40;
            sprite.v=0;
            sprite.h=0x40;
            sprite.flag16=1;
        }
    } else {
        OS_SPrintf(buf, table.entry[0], page+10);
        sprite.picture=func_02006c0c(buf,4,0);
    }
    func_0201e5b8(&sprite);
    Task_Invoke(sprite.picture);
}

static inline int set_attrs(Ov012Button *button, const unsigned char *pair) {
    unsigned char a = pair[0];
    func_ov000_021ac508(button, a, pair[1]);
    return a;
}

int func_ov012_021ca964(void) {
 Ov012State *p=&data_ov012_021cc6dc;
 Requests requests;
 Req request;
 int i;
 Ov012Button *entry;
 unsigned char a;
 func_ov000_021ab520(0,0x3f);
 func_ov000_021ab5ac(0,-16);
 func_ov000_021ab520(1,0x3f);
 func_ov000_021ab5ac(1,-16);
 func_ov000_021ab8f8();
 *(volatile unsigned short *)0x0400000a=(*(volatile unsigned short *)0x0400000a & 0x43)|0x3e90;
 *(volatile unsigned short *)0x04000008=(*(volatile unsigned short *)0x04000008 & ~3)|2;
 *(volatile unsigned short *)0x0400000a=(*(volatile unsigned short *)0x0400000a & ~3)|3;
 func_ov012_021ca814(data_ov012_021cc6dc.mode);
 requests=data_ov012_021cc180;
 func_0201e7e0();
 func_0201ef90(&data_ov012_021cc6dc.files[0],&data_ov012_021cc6dc.palettes[0],data_ov012_021cc6dc.sprites0,0,0,1,&requests.r[0],0,0x3e,&data_ov012_021cc6dc.size0);
 func_0201e7e0();
 func_0201ef90(&data_ov012_021cc6dc.files[1],&data_ov012_021cc6dc.palettes[1],data_ov012_021cc6dc.sprites1,0x3ac0,0x3e,1,&requests.r[1],0,0x40,&data_ov012_021cc6dc.size1);
 func_0201e7e0();
 func_0201ef90(&data_ov012_021cc6dc.files[2],&data_ov012_021cc6dc.palettes[2],data_ov012_021cc6dc.sprites2,0x5ac0,0x7e,1,&requests.r[2],0,0x20,&data_ov012_021cc6dc.size2);
 request=data_ov012_021cc0b0;
 func_0201e7e0();
 func_0201ef90(&data_ov012_021cc6dc.file3,&data_ov012_021cc6dc.palette3,data_ov012_021cc6dc.sprites3,0x1d680,0x40,2,&request,0,0x20,&data_ov012_021cc6dc.size3);
 func_ov000_021b1200();
 func_0202c070(data_02104f4c.language);
 func_ov000_021acebc();func_ov000_021ace84(1);func_ov000_021aed18(1);func_ov000_021af3d0(1);func_ov000_021ad3e8();func_ov000_021adc30(9);func_ov000_021adb70();func_ov000_021af338(12);func_ov000_021af368(0x120);
 *(volatile unsigned short *)0x0400000c &= ~3;
 *(volatile unsigned short *)0x0400000e=(*(volatile unsigned short *)0x0400000e & ~3)|1;
 func_ov012_021ca2a0();
 if(data_021040ac.selection==1 && ((SysFlags *)(GetSystemWork()+0x900))->mode==0) func_02037208(0x53,-1,0,1);
 if(data_021040ac.selection==1) data_021040ac.selection=0;
 p->selection=data_021040ac.selection;
 p->redraw=2;
 func_ov012_021ca450();func_020018d4(0x80);
 p->delay=0x3c;
 p->sound=func_0200a3b8();
 entry=p->buttons;
 for(i=0;(unsigned)i<1;i++,entry++) {
 func_ov000_021ac478(entry,data_ov012_021cc078[(unsigned)i][0],data_ov012_021cc078[(unsigned)i][1],data_ov012_021cc080[(unsigned)i][0],data_ov012_021cc080[(unsigned)i][1]);
 func_ov000_021ac530(entry,data_ov012_021cc07c[(unsigned)i]);
 a=set_attrs(entry,data_ov012_021cc06c[(unsigned)i]);
 entry->id=i;
 p->buttonList[(unsigned)i]=entry;
 if(func_0200a40c()==0) {func_ov000_021ac538(entry,0);func_ov000_021ac560(entry,0);}
 else if(p->sound==0) func_ov000_021ac508(entry,a,0);
 }
 func_02005800((int)func_ov012_021c9d8c);func_ov012_021c9e1c();func_0208c940();
 *(volatile unsigned *)0x04001000 |= 0x10000;
 func_ov000_021b282c(1);
 if(((SysFlags *)(GetSystemWork()+0x900))->mode!=0) ((SysFlags *)(GetSystemWork()+0x900))->mode=0;
 else {data_021040ac.lastMusic=data_021040ac.music;data_021040ac.music=0x23;func_020373cc(0x23,1,0,-1);}
 func_ov000_021ab8b4(0);
 if(((SysFlags *)(GetSystemWork()+0x900))->bit11==0 && (data_021040ac.selection==0 || data_021040ac.choice==0)) func_ov000_021ab6ec(0,16);
 else {func_ov000_021ab520(1,0x3f);func_ov000_021ab5ac(1,-16);func_ov000_021ab520(0,0x3f);func_ov000_021ab5ac(0,-16);func_ov000_021ab8f8();}
 return 1;
}

void func_ov012_021caea8(int idx, int a1, int a2, int a3, void *a4, int a5) {
    Ov012SpriteSheet *self = data_ov012_021cc6dc.sprites0[idx];

    if (a1 != -1) {
        func_0201e800(self, a1 & 0xffff);
    }

    func_0201e964(1, self->unk2c, a4, 0,
                  0, 0, a3, a2, 0, 0, a5, 0);

    if (a1 == -1) {
        func_0201e7ec(self, 1);
        func_0207fd28(self, 0x1000);
    }
}

/* The button that is pressed, if any. */
Ov012Button *func_ov012_021caf44(void) {
    Ov012Button *button = data_ov012_021cc6dc.buttons;
    int i;
    for (i = 0; i < 1; i++) {
        if (func_ov000_021ac7a8(button))
            return button;
        button++;
    }
    return 0;
}

int func_ov012_021caf80(Ov012Button *p) {
    int coords[2];
    int flag = 0;
    coords[0] = p->x << 12;
    coords[1] = p->y << 12;
    if (p->kind == 1) flag = 1;
    if (func_ov000_021ac760(p)) {
        func_ov012_021caea8(p->sprite + 1, p->palette, 2, 16, coords, 0);
    } else if (flag) {
        coords[1] += 0x1000;
        func_ov012_021caea8(p->sprite, p->palette, 2, 16, coords, 0);
    } else {
        func_ov012_021caea8(p->sprite, p->palette, 2, 16, coords, 0);
    }
    return 0;
}

void func_ov012_021cb088(void) {
    Ov012State *p = &data_ov012_021cc6dc;
    /* Selections count from 1 and the rows from 0; nav.map[p->selection - 1] does not match below. */
    Nav nav = data_ov012_021cc108;
    int x, y;
    if (func_0200617c() && !func_ov012_021caf44()) {
        int hit;
        func_02006110(&x, &y);
        x += p->x >> 12;
        y += p->y >> 12;
        hit = func_ov012_021ca36c(x, y);
        if (!p->selection) return;
        if (p->selection != hit) return;
        p->active = 1;
        p->step++;
        if (data_ov012_021cc6dc.selection == 1)
            func_02037208(0x53, -1, 0, 1);
        else
            func_02037208(0x3a, -1, 0, 1);
    } else {
        unsigned int keys = data_02104bac.keys;
        if (keys & 0xf0) {
            if (!p->selection) p->selection = 1;
            else if (keys & 0x40) p->selection = nav.map[p->selection][-4];
            else if (keys & 0x80) p->selection = nav.map[p->selection][-3];
            else if (keys & 0x10) p->selection = nav.map[p->selection][-2];
            else if (keys & 0x20) p->selection = nav.map[p->selection][-1];
            func_02037208(0x38, -1, 0, 1);
        } else {
            if (!(keys & 1)) return;
            if (!p->selection) return;
            p->active = 1;
            p->step++;
            if (data_ov012_021cc6dc.selection == 1)
                func_02037208(0x53, -1, 0, 1);
            else
                func_02037208(0x3a, -1, 0, 1);
        }
    }
}

void func_ov012_021cb320(void) {
    Ov012State *p = &data_ov012_021cc6dc;
    int i, idx;
    int pos[2];
    if (data_ov012_021cc6dc.selection != 6) return;
    if (func_ov000_021ae4c4() != 4 && func_ov000_021ae4c4() != 5 && func_ov000_021ae4c4() != 3) return;
    for (i = 0; i < 4; i++) {
        pos[0] = p->coords[i].x << 12;
        pos[1] = p->coords[i].y << 12;
        switch (i) {
        case 0: idx = 8; break;
        case 1: case 3: idx = 9; break;
        case 2: continue;
        }
        func_ov012_021caea8(idx, -1, 0, 16, pos, 0);
    }
}

void func_ov012_021cb400(int type, int index) {
    char text[0x40];
    Ov012State *p;
    const AreaTable *table;
    int i;

    table = &data_ov000_021b56b4[type];
    p = &data_ov012_021cc6dc;
    for (i = 0; i < 4; i++) {
        func_ov000_021adf18(func_0202c0c0(data_ov012_021cc120[index].first + 0x521), i, text);
        p->coords[i].x = func_ov000_021add24(text, 12, 256) - 10;
        p->coords[i].y = table->entries[i].y + 6;
    }
}

int func_ov012_021cb49c(void) {
 Ov012State *p=&data_ov012_021cc6dc;
 int done=0;
 int i;
 int index,type,a,b,result;
 const Message *table;
 Ov012Button *button;
 char buffer[0x24];
 data_ov000_021c73e4.flags |= 0x40;
 if(data_ov012_021cc6dc.delay) {
  p->delay--;
  if(!p->delay && p->sound) func_02037208(0xc6,-1,0,1);
 }
 func_ov012_021ca18c();
 switch(p->step) {
 case 0:
  if(!func_ov000_021ab6cc()) break;
  func_ov000_021aed18(1); func_0201b7fc(); func_0201c198(4);
  if(data_021040ac.resume) {
   p->active=1; p->selection=1; p->step=2;
   if(data_ov012_021cc6dc.selection==1) func_02037208(0x53,-1,0,1);
   else func_02037208(0x3a,-1,0,1);
   break;
  }
  if(func_0201be98() || func_0201bf4c()) {
   func_0201c6a0(); func_ov000_021b12a4(*func_02018b94());
   func_ov000_021aed18(0); p->step=8; break;
  }
  if(data_021040ac.selection) {
   p->selection=data_021040ac.selection; index=p->selection-1;
   if(func_ov000_021b142c()) func_ov000_021add44(func_0202c0c0(p->selection+0x516),0);
   if(data_021040ac.choice) {
    func_ov000_021aed18(0);
    table=data_ov012_021cc120;
    type=table[index].type;
    a=func_ov000_021b1e40(func_0202c0c0(table[index].first+0x51d));
    b=func_ov000_021b1e40(func_0202c0c0(table[index].second+0x521));
    func_ov000_021ae394(type,a,b,1); func_ov012_021cb400(type,index);
    func_ov000_021ae42c(data_021040ac.choice); p->step=9;
   } else p->step++;
  } else {
   if(func_ov000_021b142c()) func_ov000_021add44(func_0202c0c0(0x515),0);
   p->step++;
  }
  break;
 case 9:
  if(func_ov000_021ae4c4()==4) {
   if(!((SysFlags *)(GetSystemWork()+0x900))->bit11) func_ov000_021ab6ec(0,16);
   p->step=4;
  }
  break;
 case 8:
  if(func_ov000_021b142c()) {
   if(func_02018b48()) { func_ov012_021c9d60(0); p->step=5; }
   else { func_ov000_021adb9c(); func_ov000_021adbdc(); p->step=0; }
  }
  break;
 case 1:
  result=0;
  for(i=0,button=p->buttons;i<1U;i++,button++) {
   func_ov000_021ac578(button);
   if(func_ov000_021ac760(button)) {
    result=1; p->timer=0; p->step=6; func_02037208(0x3a,-1,0,1); break;
   }
  }
  if(!result) { func_ov012_021cb088(); func_ov012_021ca450(); }
  break;
 case 2: {
  int index,type,a,b;
  if(p->active<30) break;
  index=p->selection-1; type=data_ov012_021cc120[index].type;
  if(type==-1) {
   if(p->selection==1 && func_02019124()==255 && !((SysFlags *)(GetSystemWork()+0x900))->bit24) {
    func_ov000_021aed18(0); func_ov000_021b13b8(data_ov012_021cc60c); p->step=7;
   } else { func_ov012_021c9d60(0); p->step=5; }
  } else {
   func_ov000_021aed18(0);
   if(p->selection==6) {
    if(func_ov000_021b142c()) func_ov000_021add44(func_0202c0c0(0x525),0);
    a=func_ov000_021b1e40(func_0202c0c0(0x526)); b=func_ov000_021b1e40(func_0202c0c0(0x527));
    func_ov000_021ae394(0,a,b,0); p->step++;
   } else {
    a=func_ov000_021b1e40(func_0202c0c0(data_ov012_021cc120[index].first+0x51d)); b=func_ov000_021b1e40(func_0202c0c0(data_ov012_021cc120[index].second+0x521));
    func_ov000_021ae394(type,a,b,1); p->step+=2;
   }
  }
  p->active=0; break;
 }
 case 3:
  if(!func_ov000_021ae48c()) break;
  if(func_ov000_021ae4ac()==1) {
   index=p->selection-1;
   if(func_ov000_021b142c()) func_ov000_021add44(func_0202c0c0(p->selection+0x516),0);
   table=data_ov012_021cc120; type=table[index].type;
   a=func_ov000_021b1e40(func_0202c0c0(table[index].first+0x51d)); b=func_ov000_021b1e40(func_0202c0c0(table[index].second+0x521));
   func_ov000_021ae394(type,a,b,1); func_ov012_021cb400(type,index); p->step++;
  } else {
   func_ov000_021add44(func_0202c0c0(p->selection+0x516),0); func_ov000_021aed18(1); p->step=1;
  }
  break;
 case 4:
  func_ov012_021cb320();
  if(!func_ov000_021ae48c()) break;
  result=func_ov000_021ae4ac(); func_ov000_021aed18(1);
  if(result) {
   func_ov000_021aed18(0);
   if(p->selection==4) {
    switch(result) {
    case 1: func_ov000_021b13b8(data_ov012_021cc628); p->step=7; break;
    case 2:
     if(func_0201be64()) {
      func_0201c198(8);
      if(func_0201be98() || func_0201bf4c()) { func_0201c6a0(); func_ov000_021b12a4(*func_02018b94()); }
      else func_ov000_021b13b8(data_ov012_021cc640);
     } else {
      if(((SysFlags *)(GetSystemWork()+0x900))->bit24) {
       data_02102c64.state=data_02102c64.multiplier*data_02102c64.state+data_02102c64.increment;
       OS_SPrintf(buffer,data_ov012_021cc658,(unsigned)(((unsigned long long)(unsigned)(data_02102c64.state>>32)*4)>>32)+1);
      } else OS_SPrintf(buffer,data_ov012_021cc674);
      func_ov000_021b13b8(buffer);
     }
     p->step=7; break;
    }
   } else { func_ov012_021c9d60(0); p->step++; }
  } else { func_ov000_021aed18(1); p->step=1; }
  break;
 case 5:
  if(func_ov000_021ab6cc()) done=1;
  break;
 case 7:
  if(!func_ov000_021b142c()) break;
  func_ov000_021aed18(1);
  if(func_02018b48()) { func_ov012_021c9d60(0); p->step=5; break; }
  func_0201c198(4);
  if(func_0201be98() || func_0201bf4c()) {
   func_0201c6a0(); func_ov000_021b12a4(*func_02018b94()); func_ov000_021aed18(0); break;
  }
  if(func_ov000_021b142c()) func_ov000_021add44(func_0202c0c0(p->selection+0x516),0);
  func_ov000_021adb9c(); p->step=1; break;
 case 6:
  p->timer++;
  if(p->timer>=30) { func_ov012_021c9d60(0); p->step=5; }
  break;
 }
 i=0; button=p->buttons; while(i<1U) { func_ov000_021ac72c(button); i++; button++; }
 func_ov000_021b1ab4(); func_02005e20(1); func_02005e20(2); func_02005ca0(1); func_02005ca0(2); func_ov000_021ab8f8();
 return done;
}

/* Take the menu down again: free its pictures, paths and sprites. */
void func_ov012_021cbeb4(void) {
    func_020058b4();
    func_ov000_021aae70();
    func_ov012_021ca340();
    func_ov000_021b3810(data_ov012_021cc6dc.path154);
    func_ov000_021b3810(data_ov012_021cc6dc.route);
    func_ov000_021aaec4(data_ov012_021cc6dc.scroll);
    func_0201ef3c(data_ov012_021cc6dc.files[0], data_ov012_021cc6dc.sprites0, &data_ov012_021cc6dc.size0);
    func_0201ef3c(data_ov012_021cc6dc.files[1], data_ov012_021cc6dc.sprites1, &data_ov012_021cc6dc.size1);
    func_0201ef3c(data_ov012_021cc6dc.files[2], data_ov012_021cc6dc.sprites2, &data_ov012_021cc6dc.size2);
    func_0201ef3c(data_ov012_021cc6dc.file3, data_ov012_021cc6dc.sprites3, &data_ov012_021cc6dc.size3);
    func_0202c1ac();
    func_02005c60(1);
    func_02005c60(2);
}
