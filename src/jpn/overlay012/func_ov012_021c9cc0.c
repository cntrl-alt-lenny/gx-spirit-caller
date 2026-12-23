/* The menu of overlay 012: its state, set-up, one frame, input, drawing and clean-up.
 * The original reaches the members of the state through data_ov012_021cc5c0, the variable before it.
 * mwccarm does that only in the file that defines both, so these functions belong together. */
#include "../game/ov012_state.h"
#include <nitro/g3.h>
#include <nitro/gx.h>
#include <nitro/mi.h>
#include <nitro/os_format.h>
#include <nnsys/fnd.h>
#include <nnsys/g2d.h>
#include <nnsys/g3d_glb.h>
#include <nnsys/gfd.h>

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

extern void func_020018b4(int);
extern void func_020057e4(void (*callback)(void));
extern void func_02005898(void);
extern void func_02005910(void);
extern void func_02005be0(int flags);
extern void func_02005c44(int);
extern void func_02005c84(int which);
extern void func_02005e04(int which);
extern void func_020060f4(int *x, int *y);
extern unsigned int func_02006160(void);
extern unsigned int func_02006178(void);
extern void *func_02006bf0(const void *name, int align, int flags);
extern int func_0200a39c(void);
extern int func_0200a3f0(void);
extern int func_02013980(void);
extern int func_02018b14(void);
extern int *func_02018b60(void);
extern unsigned int func_020190f0(void);
extern void func_0201b7bc(void);
extern int func_0201be24(void);
extern int func_0201be58(void);
extern int func_0201bf0c(void);
extern void func_0201c144(int value);
extern void func_0201c64c(void);
extern int func_0201d428(Sprite *sprite);
extern void func_0201d56c(int, int);
extern unsigned char *func_0201d6bc(void *self);
extern int func_0201e564(Sprite *sprite);
extern void func_0201e78c(void);
extern void func_0201e798(void *p, int value);
extern void func_0201e7ac(void *p, int lo16);
extern void func_0201e910(int a, int b, void *c, int d, int s0, int s1, int s2, int s3, int s4, int s5, int s6, int s7);
extern void func_0201eee8(void *file, void *sprites, Ov012Size *size);
extern void func_0201ef3c(void *files, int *palettes, void *sprites, int, int, int, Req *, int, int, Ov012Size *size);
extern int func_0202ada4(int a0);
extern void func_0202c01c(int language);
extern char *func_0202c06c(int id);
extern void func_0202c158(void);
extern int func_020371b8(int, int, int, int);
extern int func_0203737c(int, int, int, int);
extern int func_0208cba8(void);
extern char *GetSystemWork(void);
extern void Task_Invoke(void *p);
extern void Task_InvokeLocked(void *p);

extern void func_ov000_021aa3c0(int x);
extern void func_ov000_021aa3d4(int v);
extern void func_ov000_021aa3e4(int, int);
extern void func_ov000_021aa7b8(int, int, int);
extern void func_ov000_021aa8ec(int, int, int);
extern void func_ov000_021aa940(Vec a, Vec b);
extern void func_ov000_021aad74(void);
extern void func_ov000_021aad90(void);
extern void func_ov000_021aade4(void *);
extern void func_ov000_021ab13c(void);
extern void func_ov000_021ab3dc(int idx, int val);
extern void func_ov000_021ab40c(int, int);
extern void func_ov000_021ab440(int, int);
extern void func_ov000_021ab4cc(int, int);
extern int func_ov000_021ab5ec(void);
extern void func_ov000_021ab60c(int, int);
extern void func_ov000_021ab7d4(int);
extern void func_ov000_021ab818(void);
extern void func_ov000_021ac398(Ov012Button *button, unsigned x, unsigned y, unsigned a, unsigned b);
extern void func_ov000_021ac428(Ov012Button *button, int, int);
extern void func_ov000_021ac450(Ov012Button *button, int);
extern void func_ov000_021ac458(Ov012Button *button, unsigned);
extern void func_ov000_021ac480(Ov012Button *button, unsigned);
extern void func_ov000_021ac498(Ov012Button *button);
extern void func_ov000_021ac64c(Ov012Button *button);
extern unsigned int func_ov000_021ac680(Ov012Button *button);
extern int func_ov000_021ac6c8(Ov012Button *button);
extern void func_ov000_021acda4(unsigned);
extern void func_ov000_021acddc(void);
extern int func_ov000_021ad308(void);
extern void func_ov000_021ada90(void);
extern int func_ov000_021adabc(void);
extern int func_ov000_021adafc(void);
extern void func_ov000_021adb50(unsigned);
extern int func_ov000_021adc44(char *str, int, int);
extern void func_ov000_021adc64(char *text, int);
extern char *func_ov000_021ade0c(char *str, int n, char *out);
extern void func_ov000_021ae288(unsigned int index, int a, int b, unsigned int mode);
extern void func_ov000_021ae320(unsigned int value);
extern int func_ov000_021ae380(void);
extern unsigned func_ov000_021ae3a0(void);
extern unsigned func_ov000_021ae3b8(void);
extern void func_ov000_021aec2c(unsigned int v);
extern void func_ov000_021af24c(unsigned);
extern void func_ov000_021af27c(int);
extern void func_ov000_021af2e4(unsigned);
extern void func_ov000_021af3d0(void);
extern void func_ov000_021af3ec(int, int, int);
extern void func_ov000_021af474(int, int, int);
extern void func_ov000_021b1114(void);
extern void func_ov000_021b11b8(int);
extern void func_ov000_021b12cc(const char *path);
extern int func_ov000_021b1340(void);
extern void func_ov000_021b19c8(void);
extern int func_ov000_021b1d54(char *text);
extern void func_ov000_021b2740(int);
extern void func_ov000_021b3658(void *out);
extern void func_ov000_021b3668(Ov012Path *path, Vec point, int duration);
extern void func_ov000_021b3688(Ov012Path *path, int mode);
extern void func_ov000_021b370c(Vec *out, const Ov012Path *path, int t);
extern void func_ov000_021b3724(Ov012Path *path);

extern void func_ov012_021c9c80(void *);
extern void func_ov012_021c9cac(void);
void func_ov012_021ca1c0(void);
void func_ov012_021ca370(void);
void func_ov012_021ca734(int mode);
void func_ov012_021cadc8(int idx, int a1, int a2, int a3, void *a4, int a5);
Ov012Button *func_ov012_021cae64(void);

extern char data_02104e3c[];
extern Shared data_02103fcc;
extern Pad data_02104acc;
extern Save data_02104e6c;
extern Random data_02102b84;
extern Global data_ov000_021c7304;
extern const AreaTable data_ov000_021b55c0[];
extern unsigned char data_ov012_021cbf8c[][2];
extern u16 data_ov012_021cbf98[][2];
extern int data_ov012_021cbf9c[];
extern u16 data_ov012_021cbfa0[][2];
extern Positions data_ov012_021cbfc4;
extern Req data_ov012_021cbfd0;
extern NameTable data_ov012_021cbff8;
extern NameTable data_ov012_021cc010;
extern Nav data_ov012_021cc028;
extern const Message data_ov012_021cc040[];
extern NameTable data_ov012_021cc058;
extern const VecTable data_ov012_021cc070;
extern Requests data_ov012_021cc0a0;
extern ChoiceTable data_ov012_021cc108;
extern char data_ov012_021cc52c[], data_ov012_021cc548[], data_ov012_021cc560[], data_ov012_021cc578[], data_ov012_021cc594[];

int data_ov012_021cc5c0[15] = {0};
Ov012State data_ov012_021cc5fc = {0};

static inline Vec pathPoint(const Ov012Path *path, int t) {
    Vec point;
    func_ov000_021b370c(&point, path, t);
    return point;
}

int func_ov012_021c9cc0(u16 *p) {
    Vec position;
    position = pathPoint(data_ov012_021cc5fc.route, 0x1000 - *p);
    Vec origin = {0, 0, 0};
    func_ov000_021aa940(origin, position);
    --*p;
    return 1;
}

void func_ov012_021c9d3c(void) {
    Ov012State *state = &data_ov012_021cc5fc;
    VecTable table;
    Vec v;
    unsigned j;
    int i, offset;
    func_ov000_021aa3d4((int)data_ov012_021cc5fc.view);
    func_ov000_021aa3e4(0,0);
    func_ov000_021aa7b8(0,0,0xa000);
    func_ov000_021aa8ec(0,0,0);
    table = data_ov012_021cc070;
    func_ov000_021b3658(&data_ov012_021cc5fc.route);
    for(i=0,offset=0;i<8;i++,offset+=0x1000) {
        for(j=0;j<4;j++) {
            v=table.row[j];
            v.y+=offset;
            func_ov000_021b3668(state->route,v,0x1000);
        }
    }
    func_ov000_021b3688(state->route,1);
    func_ov000_021aa3c0((int)func_ov012_021c9cc0);
    func_ov000_021aa3d4((int)state->view2);
    func_ov000_021aa3e4(0,1);
    func_ov000_021aa7b8(0,0,0xa000);
    func_ov000_021aa8ec(0,0,0);
}

/* Set up the overlay: clear its state, video memory, palettes and sprites, then set the display
 * registers and the 3D heap. */
int func_ov012_021c9e68(void) {
    Fill32(0,&data_ov012_021cc5fc,sizeof(Ov012State));
    func_02005910();
    GX_SetBankForLCDC(0x1ff);
    MIi_CpuClearFast(0,(void *)0x6800000,0xa4000);
    func_0208cba8();
    MIi_CpuClearFast(0xc0,(void *)0x7000000,0x400);
    MIi_CpuClearFast(0,(void *)0x5000000,0x400);
    func_ov000_021ab13c();
    G3X_InitMtxStack();
    GX_SetBankForBG(1);
    GX_SetBankForBGExtPltt(0x40);
    GX_SetBankForOBJ(2);
    GX_SetBankForOBJExtPltt(0x20);
    GX_SetGraphicsMode(1,0,0);
    func_ov000_021ab3dc(0,0x12);
    *(volatile u16 *)0x4000060 &= 0xffffcffd;
    *(volatile u16 *)0x4000060 = (*(volatile u16 *)0x4000060 & ~0x3000) | 0x10;
    *(volatile u16 *)0x4000060 &= 0xcffb;
    *(volatile u16 *)0x4000060 = (*(volatile u16 *)0x4000060 & ~0x3000) | 8;
    *(volatile u32 *)0x4000540 = 2;
    G3X_SetClearColor(0,0x1f,0x7fff,0x3f,0);
    *(volatile u32 *)0x4000580 = 0xbfff0000;
    NNS_FndInitAllocatorForExpHeap(&data_ov012_021cc5fc.heap,*(int *)(data_02104e3c+0x1c),4);
    NNS_GfdInitFrmTexVramManager(2,1);
    NNS_GfdInitFrmPlttVramManager(0x10000,1);
    GX_SetBankForSubBG(4);
    GX_SetBankForSubOBJ(8);
    GX_SetBankForSubBGExtPltt(0x80);
    GX_SetBankForSubOBJExtPltt(0x100);
    GXS_SetGraphicsMode(0);
    func_ov000_021ab3dc(1,0x11);
    *(volatile u16 *)0x4000304 &= ~0x8000;
    *(volatile u32 *)0x4000000 = (*(volatile u32 *)0x4000000 & 0xffcfffef) | 0x200010;
    *(volatile u32 *)0x4001000 = (*(volatile u32 *)0x4001000 & 0xffcfffef) | 0x200010;
    func_0201d56c(4,2);
    func_0201d56c(9,2);
    func_ov000_021af3d0();
    func_0202ada4((int)data_ov012_021cc5c0);
    func_ov000_021aad74();
    func_02005be0(1);
    func_02005be0(2);
    NNS_G3dGlbInit();
    data_ov012_021cc5fc.shown = 0xff;
    data_ov012_021cc5fc.x=0;
    data_ov012_021cc5fc.y=0;
    return 1;
}

void func_ov012_021ca0ac(void) {
    Ov012State *state = &data_ov012_021cc5fc;
    Positions positions = data_ov012_021cbfc4;
    /* Six bytes inside data_ov012_021cbfa0.c, reached from the first constant as the original does. */
    Indices indices = *(Indices *)((char *)data_ov012_021cbf8c + 0x24);
    int coords[2];
    int slot = data_ov012_021cc5fc.selection;
    int index = slot - 1;
    if (slot == 0) return;

    if (state->active == 0) return;
    if (state->active < 255) state->active++;
    coords[0] = positions.p[index].x << 12;
    coords[1] = positions.p[index].y << 12;
    func_ov012_021cadc8(indices.p[index], -1, 0, 16, coords, 0);
}

/* Load the picture of the lower screen: the map (mode 0) or the choices of one map entry (mode 1). */
void func_ov012_021ca1c0(void) {
    Ov012State *state = &data_ov012_021cc5fc;
    NameTable names = data_ov012_021cbff8;
    const char *name;
    if (data_ov012_021cc5fc.task != 0)
        Task_InvokeLocked(state->task);
    switch (state->mode) {
    case 0:
        name = names.entry[0];
        break;
    case 1:
        name = names.entry[state->selection];
        break;
    }
    state->task = func_02006bf0(name, 4, 0);
    state->tiles = func_0201d6bc(state->task);
}

void func_ov012_021ca260(void) {
    Ov012State *state = &data_ov012_021cc5fc;
    if (data_ov012_021cc5fc.task == 0) return;
    Task_InvokeLocked(state->task);
}

/* The colour number of one pixel of that picture. */
int func_ov012_021ca28c(int x, int y) {
    Ov012State *state = &data_ov012_021cc5fc;
    int row = y >> 3;
    int col = x & 7;
    int subrow = y & 7;
    int nib = col & 1;
    switch (data_ov012_021cc5fc.mode) {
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

void func_ov012_021ca31c(int show) {
    Ov012State *state = &data_ov012_021cc5fc;
    if (show != 0) {
        int page = func_02013980();
        func_ov000_021af474(state->selection, 0x10, page);
    } else {
        int page = func_02013980();
        func_ov000_021af3ec(state->selection, 0x10, page);
    }
}

void func_ov012_021ca370(void) {
    Ov012State *state = &data_ov012_021cc5fc;
    int sel;
    int x, y;
    if ((func_02006178() && !func_ov012_021cae64()) ||
        (data_02104acc.keys & 0xf0) ||
        state->redraw) {
        func_020060f4(&x, &y);
        x = (state->x >> 12) + x;
        y = (state->y >> 12) + y;
        if ((data_02104acc.keys & 0xf0) ||
            state->redraw) {
            sel = state->selection;
        } else {
            sel = func_ov012_021ca28c(x, y);
            switch (state->mode) {
            case 0: state->selection = sel; break;
            case 1: state->choice = sel; break;
            }
        }
        if (state->shown != sel) {
            NameTable names = data_ov012_021cc010;
            /* Rows for selections 1 to 5; choices.entry[state->selection - 1] does not match below. */
            ChoiceTable choices = data_ov012_021cc108;
            state->shown = sel;
            func_ov000_021ab40c(0, 1);
            state->unk160 = 0;
            if (sel != 0) {
                switch (state->mode) {
                case 0:
                    *(volatile unsigned short *)0x04000008 = (*(volatile unsigned short *)0x04000008 & 0x43) | 0x3f84;
                    state->picture = func_02006bf0(names.entry[sel-1], 4, 0);
                    break;
                case 1:
                    *(volatile unsigned short *)0x04000008 = (*(volatile unsigned short *)0x04000008 & 0x43) | 0xe004;
                    state->picture = func_02006bf0((choices.entry - 1)[state->selection][sel-1], 4, 0);
                    break;
                }
                if (func_ov000_021b1340())
                    func_ov000_021adc64(func_0202c06c(state->selection + 0x516), 0);
            }
            if (state->redraw == 2)
                func_ov000_021af474(sel, 0x10, func_02013980());
            else
                func_ov012_021ca31c(0);
        }
    }
    state->redraw = 0;
}

void func_ov012_021ca5fc(void) {
    Ov012State *state = &data_ov012_021cc5fc;
    Sprite sprite;
    if (data_ov012_021cc5fc.picture == 0) return;
    func_0201d428(&sprite);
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
    func_0201e564(&sprite);
    Task_Invoke(sprite.picture);
    state->picture = 0;
    func_ov000_021ab3dc(0, 1);
    GX_SetGraphicsMode(1, 0, 0);
}

void func_ov012_021ca734(int mode) {
    Sprite sprite;
    NameTable table;
    char buf[0x20];
    Ov012State *state = &data_ov012_021cc5fc;
    int page = func_02013980();
    table=data_ov012_021cc058;
    func_0201d428(&sprite);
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
            sprite.picture=func_02006bf0(table.entry[state->selection],4,0);
            sprite.u=0;
            sprite.w=0x40;
            sprite.v=0;
            sprite.h=0x40;
            sprite.flag16=1;
        }
    } else {
        OS_SPrintf(buf, table.entry[0], page+10);
        sprite.picture=func_02006bf0(buf,4,0);
    }
    func_0201e564(&sprite);
    Task_Invoke(sprite.picture);
}

static inline int set_attrs(Ov012Button *button, const unsigned char *pair) {
    unsigned char a = pair[0];
    func_ov000_021ac428(button, a, pair[1]);
    return a;
}

int func_ov012_021ca884(void) {
 Ov012State *p=&data_ov012_021cc5fc;
 Requests requests;
 Req request;
 int i;
 Ov012Button *entry;
 unsigned char a;
 func_ov000_021ab440(0,0x3f);
 func_ov000_021ab4cc(0,-16);
 func_ov000_021ab440(1,0x3f);
 func_ov000_021ab4cc(1,-16);
 func_ov000_021ab818();
 *(volatile unsigned short *)0x0400000a=(*(volatile unsigned short *)0x0400000a & 0x43)|0x3e90;
 *(volatile unsigned short *)0x04000008=(*(volatile unsigned short *)0x04000008 & ~3)|2;
 *(volatile unsigned short *)0x0400000a=(*(volatile unsigned short *)0x0400000a & ~3)|3;
 func_ov012_021ca734(data_ov012_021cc5fc.mode);
 requests=data_ov012_021cc0a0;
 func_0201e78c();
 func_0201ef3c(&data_ov012_021cc5fc.files[0],&data_ov012_021cc5fc.palettes[0],data_ov012_021cc5fc.sprites0,0,0,1,&requests.r[0],0,0x3e,&data_ov012_021cc5fc.size0);
 func_0201e78c();
 func_0201ef3c(&data_ov012_021cc5fc.files[1],&data_ov012_021cc5fc.palettes[1],data_ov012_021cc5fc.sprites1,0x3ac0,0x3e,1,&requests.r[1],0,0x40,&data_ov012_021cc5fc.size1);
 func_0201e78c();
 func_0201ef3c(&data_ov012_021cc5fc.files[2],&data_ov012_021cc5fc.palettes[2],data_ov012_021cc5fc.sprites2,0x5ac0,0x7e,1,&requests.r[2],0,0x20,&data_ov012_021cc5fc.size2);
 request=data_ov012_021cbfd0;
 func_0201e78c();
 func_0201ef3c(&data_ov012_021cc5fc.file3,&data_ov012_021cc5fc.palette3,data_ov012_021cc5fc.sprites3,0x1d680,0x40,2,&request,0,0x20,&data_ov012_021cc5fc.size3);
 func_ov000_021b1114();
 func_0202c01c(data_02104e6c.language);
 func_ov000_021acddc();func_ov000_021acda4(1);func_ov000_021aec2c(1);func_ov000_021af2e4(1);func_ov000_021ad308();func_ov000_021adb50(9);func_ov000_021ada90();func_ov000_021af24c(12);func_ov000_021af27c(0x120);
 *(volatile unsigned short *)0x0400000c &= ~3;
 *(volatile unsigned short *)0x0400000e=(*(volatile unsigned short *)0x0400000e & ~3)|1;
 func_ov012_021ca1c0();
 if(data_02103fcc.selection==1 && ((SysFlags *)(GetSystemWork()+0x900))->mode==0) func_020371b8(0x53,-1,0,1);
 if(data_02103fcc.selection==1) data_02103fcc.selection=0;
 p->selection=data_02103fcc.selection;
 p->redraw=2;
 func_ov012_021ca370();func_020018b4(0x80);
 p->delay=0x3c;
 p->sound=func_0200a39c();
 entry=p->buttons;
 for(i=0;(unsigned)i<1;i++,entry++) {
 func_ov000_021ac398(entry,data_ov012_021cbf98[(unsigned)i][0],data_ov012_021cbf98[(unsigned)i][1],data_ov012_021cbfa0[(unsigned)i][0],data_ov012_021cbfa0[(unsigned)i][1]);
 func_ov000_021ac450(entry,data_ov012_021cbf9c[(unsigned)i]);
 a=set_attrs(entry,data_ov012_021cbf8c[(unsigned)i]);
 entry->id=i;
 p->buttonList[(unsigned)i]=entry;
 if(func_0200a3f0()==0) {func_ov000_021ac458(entry,0);func_ov000_021ac480(entry,0);}
 else if(p->sound==0) func_ov000_021ac428(entry,a,0);
 }
 func_020057e4(func_ov012_021c9cac);func_ov012_021c9d3c();GX_DispOn();
 *(volatile unsigned *)0x04001000 |= 0x10000;
 func_ov000_021b2740(1);
 if(((SysFlags *)(GetSystemWork()+0x900))->mode!=0) ((SysFlags *)(GetSystemWork()+0x900))->mode=0;
 else {data_02103fcc.lastMusic=data_02103fcc.music;data_02103fcc.music=0x23;func_0203737c(0x23,1,0,-1);}
 func_ov000_021ab7d4(0);
 if(((SysFlags *)(GetSystemWork()+0x900))->bit11==0 && (data_02103fcc.selection==0 || data_02103fcc.choice==0)) func_ov000_021ab60c(0,16);
 else {func_ov000_021ab440(1,0x3f);func_ov000_021ab4cc(1,-16);func_ov000_021ab440(0,0x3f);func_ov000_021ab4cc(0,-16);func_ov000_021ab818();}
 return 1;
}

void func_ov012_021cadc8(int idx, int a1, int a2, int a3, void *a4, int a5) {
    Ov012SpriteSheet *self = data_ov012_021cc5fc.sprites0[idx];

    if (a1 != -1) {
        func_0201e7ac(self, a1 & 0xffff);
    }

    func_0201e910(1, self->unk2c, a4, 0,
                  0, 0, a3, a2, 0, 0, a5, 0);

    if (a1 == -1) {
        func_0201e798(self, 1);
        NNS_G2dTickCellAnimation(self, 0x1000);
    }
}

/* The button that is pressed, if any. */
Ov012Button *func_ov012_021cae64(void) {
    Ov012Button *button = data_ov012_021cc5fc.buttons;
    int i;
    for (i = 0; i < 1; i++) {
        if (func_ov000_021ac6c8(button))
            return button;
        button++;
    }
    return 0;
}

int func_ov012_021caea0(Ov012Button *p) {
    int coords[2];
    int flag = 0;
    coords[0] = p->x << 12;
    coords[1] = p->y << 12;
    if (p->kind == 1) flag = 1;
    if (func_ov000_021ac680(p)) {
        func_ov012_021cadc8(p->sprite + 1, p->palette, 2, 16, coords, 0);
    } else if (flag) {
        coords[1] += 0x1000;
        func_ov012_021cadc8(p->sprite, p->palette, 2, 16, coords, 0);
    } else {
        func_ov012_021cadc8(p->sprite, p->palette, 2, 16, coords, 0);
    }
    return 0;
}

void func_ov012_021cafa8(void) {
    Ov012State *p = &data_ov012_021cc5fc;
    /* Selections count from 1 and the rows from 0; nav.map[p->selection - 1] does not match below. */
    Nav nav = data_ov012_021cc028;
    int x, y;
    if (func_02006160() && !func_ov012_021cae64()) {
        int hit;
        func_020060f4(&x, &y);
        x += p->x >> 12;
        y += p->y >> 12;
        hit = func_ov012_021ca28c(x, y);
        if (!p->selection) return;
        if (p->selection != hit) return;
        p->active = 1;
        p->step++;
        if (data_ov012_021cc5fc.selection == 1)
            func_020371b8(0x53, -1, 0, 1);
        else
            func_020371b8(0x3a, -1, 0, 1);
    } else {
        unsigned int keys = data_02104acc.keys;
        if (keys & 0xf0) {
            if (!p->selection) p->selection = 1;
            else if (keys & 0x40) p->selection = (nav.map - 1)[p->selection][0];
            else if (keys & 0x80) p->selection = (nav.map - 1)[p->selection][1];
            else if (keys & 0x10) p->selection = (nav.map - 1)[p->selection][2];
            else if (keys & 0x20) p->selection = (nav.map - 1)[p->selection][3];
            func_020371b8(0x38, -1, 0, 1);
        } else {
            if (!(keys & 1)) return;
            if (!p->selection) return;
            p->active = 1;
            p->step++;
            if (data_ov012_021cc5fc.selection == 1)
                func_020371b8(0x53, -1, 0, 1);
            else
                func_020371b8(0x3a, -1, 0, 1);
        }
    }
}

void func_ov012_021cb240(void) {
    Ov012State *p = &data_ov012_021cc5fc;
    int i, idx;
    int pos[2];
    if (data_ov012_021cc5fc.selection != 6) return;
    if (func_ov000_021ae3b8() != 4 && func_ov000_021ae3b8() != 5 && func_ov000_021ae3b8() != 3) return;
    for (i = 0; i < 4; i++) {
        pos[0] = p->coords[i].x << 12;
        pos[1] = p->coords[i].y << 12;
        switch (i) {
        case 0: idx = 8; break;
        case 1: case 3: idx = 9; break;
        case 2: continue;
        }
        func_ov012_021cadc8(idx, -1, 0, 16, pos, 0);
    }
}

void func_ov012_021cb320(int type, int index) {
    char text[0x40];
    Ov012State *p;
    const AreaTable *table;
    int i;

    table = &data_ov000_021b55c0[type];
    p = &data_ov012_021cc5fc;
    for (i = 0; i < 4; i++) {
        func_ov000_021ade0c(func_0202c06c(data_ov012_021cc040[index].first + 0x521), i, text);
        p->coords[i].x = func_ov000_021adc44(text, 12, 256) - 10;
        p->coords[i].y = table->entries[i].y + 6;
    }
}

int func_ov012_021cb3bc(void) {
 Ov012State *p=&data_ov012_021cc5fc;
 int done=0;
 int i;
 int index,type,a,b,result;
 const Message *table;
 Ov012Button *button;
 char buffer[0x24];
 data_ov000_021c7304.flags |= 0x40;
 if(data_ov012_021cc5fc.delay) {
  p->delay--;
  if(!p->delay && p->sound) func_020371b8(0xc6,-1,0,1);
 }
 func_ov012_021ca0ac();
 switch(p->step) {
 case 0:
  if(!func_ov000_021ab5ec()) break;
  func_ov000_021aec2c(1); func_0201b7bc(); func_0201c144(4);
  if(data_02103fcc.resume) {
   p->active=1; p->selection=1; p->step=2;
   if(data_ov012_021cc5fc.selection==1) func_020371b8(0x53,-1,0,1);
   else func_020371b8(0x3a,-1,0,1);
   break;
  }
  if(func_0201be58() || func_0201bf0c()) {
   func_0201c64c(); func_ov000_021b11b8(*func_02018b60());
   func_ov000_021aec2c(0); p->step=8; break;
  }
  if(data_02103fcc.selection) {
   p->selection=data_02103fcc.selection; index=p->selection-1;
   if(func_ov000_021b1340()) func_ov000_021adc64(func_0202c06c(p->selection+0x516),0);
   if(data_02103fcc.choice) {
    func_ov000_021aec2c(0);
    table=data_ov012_021cc040;
    type=table[index].type;
    a=func_ov000_021b1d54(func_0202c06c(table[index].first+0x51d));
    b=func_ov000_021b1d54(func_0202c06c(table[index].second+0x521));
    func_ov000_021ae288(type,a,b,1); func_ov012_021cb320(type,index);
    func_ov000_021ae320(data_02103fcc.choice); p->step=9;
   } else p->step++;
  } else {
   if(func_ov000_021b1340()) func_ov000_021adc64(func_0202c06c(0x515),0);
   p->step++;
  }
  break;
 case 9:
  if(func_ov000_021ae3b8()==4) {
   if(!((SysFlags *)(GetSystemWork()+0x900))->bit11) func_ov000_021ab60c(0,16);
   p->step=4;
  }
  break;
 case 8:
  if(func_ov000_021b1340()) {
   if(func_02018b14()) { func_ov012_021c9c80(0); p->step=5; }
   else { func_ov000_021adabc(); func_ov000_021adafc(); p->step=0; }
  }
  break;
 case 1:
  result=0;
  for(i=0,button=p->buttons;i<1U;i++,button++) {
   func_ov000_021ac498(button);
   if(func_ov000_021ac680(button)) {
    result=1; p->timer=0; p->step=6; func_020371b8(0x3a,-1,0,1); break;
   }
  }
  if(!result) { func_ov012_021cafa8(); func_ov012_021ca370(); }
  break;
 case 2: {
  int index,type,a,b;
  if(p->active<30) break;
  index=p->selection-1; type=data_ov012_021cc040[index].type;
  if(type==-1) {
   if(p->selection==1 && func_020190f0()==255 && !((SysFlags *)(GetSystemWork()+0x900))->bit24) {
    func_ov000_021aec2c(0); func_ov000_021b12cc(data_ov012_021cc52c); p->step=7;
   } else { func_ov012_021c9c80(0); p->step=5; }
  } else {
   func_ov000_021aec2c(0);
   if(p->selection==6) {
    if(func_ov000_021b1340()) func_ov000_021adc64(func_0202c06c(0x525),0);
    a=func_ov000_021b1d54(func_0202c06c(0x526)); b=func_ov000_021b1d54(func_0202c06c(0x527));
    func_ov000_021ae288(0,a,b,0); p->step++;
   } else {
    a=func_ov000_021b1d54(func_0202c06c(data_ov012_021cc040[index].first+0x51d)); b=func_ov000_021b1d54(func_0202c06c(data_ov012_021cc040[index].second+0x521));
    func_ov000_021ae288(type,a,b,1); p->step+=2;
   }
  }
  p->active=0; break;
 }
 case 3:
  if(!func_ov000_021ae380()) break;
  if(func_ov000_021ae3a0()==1) {
   index=p->selection-1;
   if(func_ov000_021b1340()) func_ov000_021adc64(func_0202c06c(p->selection+0x516),0);
   table=data_ov012_021cc040; type=table[index].type;
   a=func_ov000_021b1d54(func_0202c06c(table[index].first+0x51d)); b=func_ov000_021b1d54(func_0202c06c(table[index].second+0x521));
   func_ov000_021ae288(type,a,b,1); func_ov012_021cb320(type,index); p->step++;
  } else {
   func_ov000_021adc64(func_0202c06c(p->selection+0x516),0); func_ov000_021aec2c(1); p->step=1;
  }
  break;
 case 4:
  func_ov012_021cb240();
  if(!func_ov000_021ae380()) break;
  result=func_ov000_021ae3a0(); func_ov000_021aec2c(1);
  if(result) {
   func_ov000_021aec2c(0);
   if(p->selection==4) {
    switch(result) {
    case 1: func_ov000_021b12cc(data_ov012_021cc548); p->step=7; break;
    case 2:
     if(func_0201be24()) {
      func_0201c144(8);
      if(func_0201be58() || func_0201bf0c()) { func_0201c64c(); func_ov000_021b11b8(*func_02018b60()); }
      else func_ov000_021b12cc(data_ov012_021cc560);
     } else {
      if(((SysFlags *)(GetSystemWork()+0x900))->bit24) {
       data_02102b84.state=data_02102b84.multiplier*data_02102b84.state+data_02102b84.increment;
       OS_SPrintf(buffer,data_ov012_021cc578,(unsigned)(((unsigned long long)(unsigned)(data_02102b84.state>>32)*4)>>32)+1);
      } else OS_SPrintf(buffer,data_ov012_021cc594);
      func_ov000_021b12cc(buffer);
     }
     p->step=7; break;
    }
   } else { func_ov012_021c9c80(0); p->step++; }
  } else { func_ov000_021aec2c(1); p->step=1; }
  break;
 case 5:
  if(func_ov000_021ab5ec()) done=1;
  break;
 case 7:
  if(!func_ov000_021b1340()) break;
  func_ov000_021aec2c(1);
  if(func_02018b14()) { func_ov012_021c9c80(0); p->step=5; break; }
  func_0201c144(4);
  if(func_0201be58() || func_0201bf0c()) {
   func_0201c64c(); func_ov000_021b11b8(*func_02018b60()); func_ov000_021aec2c(0); break;
  }
  if(func_ov000_021b1340()) func_ov000_021adc64(func_0202c06c(p->selection+0x516),0);
  func_ov000_021adabc(); p->step=1; break;
 case 6:
  p->timer++;
  if(p->timer>=30) { func_ov012_021c9c80(0); p->step=5; }
  break;
 }
 i=0; button=p->buttons; while(i<1U) { func_ov000_021ac64c(button); i++; button++; }
 func_ov000_021b19c8(); func_02005e04(1); func_02005e04(2); func_02005c84(1); func_02005c84(2); func_ov000_021ab818();
 return done;
}

/* Take the menu down again: free its pictures, paths and sprites. */
void func_ov012_021cbdd4(void) {
    func_02005898();
    func_ov000_021aad90();
    func_ov012_021ca260();
    func_ov000_021b3724(data_ov012_021cc5fc.path154);
    func_ov000_021b3724(data_ov012_021cc5fc.route);
    func_ov000_021aade4(data_ov012_021cc5fc.scroll);
    func_0201eee8(data_ov012_021cc5fc.files[0], data_ov012_021cc5fc.sprites0, &data_ov012_021cc5fc.size0);
    func_0201eee8(data_ov012_021cc5fc.files[1], data_ov012_021cc5fc.sprites1, &data_ov012_021cc5fc.size1);
    func_0201eee8(data_ov012_021cc5fc.files[2], data_ov012_021cc5fc.sprites2, &data_ov012_021cc5fc.size2);
    func_0201eee8(data_ov012_021cc5fc.file3, data_ov012_021cc5fc.sprites3, &data_ov012_021cc5fc.size3);
    func_0202c158();
    func_02005c44(1);
    func_02005c44(2);
}
