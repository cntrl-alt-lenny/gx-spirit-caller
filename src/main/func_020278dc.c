typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef enum { SCR_256x256, SCR_512x256, SCR_256x512, SCR_512x512 } ScreenSize;
typedef enum { COLOR_16, COLOR_256 } ColorMode;
typedef enum { SCR_BASE_0000, SCR_BASE_0800, SCR_BASE_1000, SCR_BASE_1800, SCR_BASE_2000, SCR_BASE_2800, SCR_BASE_3000 } ScreenBase;
typedef enum { CHR_BASE_00000, CHR_BASE_04000, CHR_BASE_3c000 = 15 } CharBase;
typedef enum { EXT_PLTT_01, EXT_PLTT_23 } ExtPltt;
typedef struct { u32 words[26]; } Saved;
typedef struct { int x, y, z; } Vec;
typedef struct {
    void *name;
    u8 colorMode, screenSize;
    u16 pad;
    u32 offset;
    int count;
    Vec pos;
    u32 flags;
} Request;
typedef struct {
    char pad0[8];
    int w8;
    int wc;
    short h10;
    u16 pad12;
    u16 mode : 4, flag : 1, rest : 11;
    u32 x : 7, y : 7, color : 3, rest2 : 15;
    u32 a : 8, b : 8;
    char pad20[8];
} Sub;
typedef struct {
    Saved saved;
    Request req;
    int w88;
    Sub sub;
    Vec pos;
    u8 padc0[12];
    short handle;
    u8 ce;
    u8 busy : 1;
    void *task;
    short kind;
    u8 padd6[8];
    u16 active : 1, visible : 1, third : 1;
} Obj;

extern void Fill32(int value, void *dest, int size);
extern int func_02027e44(Obj *o);
extern int func_02027ee4(Obj *p);
extern int func_02028024(Obj *o);
extern int func_0201d47c(Sub *o);
extern unsigned int func_0208cc08(void);

#define REG16(addr) (*(u16 *)(addr))

static inline void SetBG0Control(ScreenSize size, ColorMode color, ScreenBase scr, CharBase chr, ExtPltt ext) {
    REG16(0x04000008) = (u16)((REG16(0x04000008) & 0x43) | (size << 14) | (color << 7) | (scr << 8) | (chr << 2) | (ext << 13));
}
static inline void SetBG1Control(ScreenSize size, ColorMode color, ScreenBase scr, CharBase chr, ExtPltt ext) {
    REG16(0x0400000a) = (u16)((REG16(0x0400000a) & 0x43) | (size << 14) | (color << 7) | (scr << 8) | (chr << 2) | (ext << 13));
}
static inline void SetBG2Control(ScreenSize size, ColorMode color, ScreenBase scr, CharBase chr) {
    REG16(0x0400000c) = (u16)((REG16(0x0400000c) & 0x43) | (size << 14) | (color << 7) | (scr << 8) | (chr << 2));
}
static inline void SetBG3Control(ScreenSize size, ColorMode color, ScreenBase scr, CharBase chr) {
    REG16(0x0400000e) = (u16)((REG16(0x0400000e) & 0x43) | (size << 14) | (color << 7) | (scr << 8) | (chr << 2));
}
static inline void SetSubBG0Control(ScreenSize size, ColorMode color, ScreenBase scr, CharBase chr, ExtPltt ext) {
    REG16(0x04001008) = (u16)((REG16(0x04001008) & 0x43) | (size << 14) | (color << 7) | (scr << 8) | (chr << 2) | (ext << 13));
}
static inline void SetSubBG1Control(ScreenSize size, ColorMode color, ScreenBase scr, CharBase chr, ExtPltt ext) {
    REG16(0x0400100a) = (u16)((REG16(0x0400100a) & 0x43) | (size << 14) | (color << 7) | (scr << 8) | (chr << 2) | (ext << 13));
}
static inline void SetSubBG2Control(ScreenSize size, ColorMode color, ScreenBase scr, CharBase chr) {
    REG16(0x0400100c) = (u16)((REG16(0x0400100c) & 0x43) | (size << 14) | (color << 7) | (scr << 8) | (chr << 2));
}
static inline void SetSubBG3Control(ScreenSize size, ColorMode color, ScreenBase scr, CharBase chr) {
    REG16(0x0400100e) = (u16)((REG16(0x0400100e) & 0x43) | (size << 14) | (color << 7) | (scr << 8) | (chr << 2));
}

int func_020278dc(Obj *o, Request *r) {
    Saved saved = o->saved;
    int kind = o->kind;
    u32 bank;

    Fill32(0, o, 0xe0);
    o->saved = saved;
    o->kind = kind;
    o->req = *r;
    o->pos = r->pos;
    o->visible = 1;
    o->third = 1;
    o->active = 1;
    o->handle = -1;
    o->busy = 0;
    bank = (r->flags & 2) ? r->offset >> 14 : 0;
    switch (o->kind) {
    case 0:
        SetBG0Control((ScreenSize)r->screenSize, (ColorMode)r->colorMode, SCR_BASE_0000, (CharBase)(bank + 1),
                      func_0208cc08() == 0x20 ? EXT_PLTT_01 : EXT_PLTT_23);
        break;
    case 1:
        SetBG1Control((ScreenSize)r->screenSize, (ColorMode)r->colorMode, SCR_BASE_1000, (CharBase)(bank + 1),
                      func_0208cc08() == 0x20 ? EXT_PLTT_01 : EXT_PLTT_23);
        break;
    case 2:
        SetBG2Control((ScreenSize)r->screenSize, (ColorMode)r->colorMode, SCR_BASE_2000, (CharBase)(bank + 1));
        break;
    case 3:
        SetBG3Control((ScreenSize)r->screenSize, (ColorMode)r->colorMode, SCR_BASE_3000, (CharBase)(bank + 1));
        break;
    case 4:
        SetSubBG0Control((ScreenSize)r->screenSize, (ColorMode)r->colorMode, SCR_BASE_0000, (CharBase)(bank + 1), EXT_PLTT_23);
        break;
    case 5:
        SetSubBG1Control((ScreenSize)r->screenSize, (ColorMode)r->colorMode, SCR_BASE_1000, (CharBase)(bank + 1), EXT_PLTT_23);
        break;
    case 6:
        SetSubBG2Control((ScreenSize)r->screenSize, (ColorMode)r->colorMode, SCR_BASE_2000, (CharBase)(bank + 1));
        break;
    case 7:
        SetSubBG3Control((ScreenSize)r->screenSize, (ColorMode)r->colorMode, SCR_BASE_3000, (CharBase)(bank + 1));
        break;
    }
    func_02028024(o);
    func_02027ee4(o);
    func_0201d47c(&o->sub);
    o->sub.x = o->pos.x >> 4;
    o->sub.y = o->pos.y >> 4;
    o->sub.w8 = 0;
    o->sub.wc = (r->flags & 4) ? -1 : r->offset - (bank << 14);
    o->sub.h10 = (r->flags & 8) ? -1 : (short)r->count;
    o->sub.flag = (u16)((r->flags & 1) ? 1 : 0);
    switch (o->kind) {
    case 0: o->sub.mode = 0; o->sub.color = func_0208cc08() == 0x20 ? 0 : 2; break;
    case 1: o->sub.mode = 1; o->sub.color = func_0208cc08() == 0x20 ? 1 : 3; break;
    case 2: o->sub.mode = 2; o->sub.color = 2; break;
    case 3: o->sub.mode = 3; o->sub.color = 3; break;
    case 4: o->sub.mode = 5; o->sub.color = 2; break;
    case 5: o->sub.mode = 6; o->sub.color = 3; break;
    case 6: o->sub.mode = 7; o->sub.color = 2; break;
    case 7: o->sub.mode = 8; o->sub.color = 3; break;
    }
    func_02027e44(o);
    return 1;
}
