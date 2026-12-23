#include "../game/ov004_core.h"

typedef struct {
    u32 resource, unk4, unk8, unkc;
    u16 unk10, unk12;
    unsigned short f14:4, flag14:1, rest14:11;
    u16 f16;
    unsigned px:7, py:7, mode:3, rest18:15;
    unsigned a:8, b:8, rest1c:16;
    u32 unk20, unk24;
} Obj;
struct G4f4c {
    unsigned char pad0[4];
    unsigned f4 : 3;
    unsigned rest4 : 29;
    char pad8[0xa34];
    unsigned char b3c_lo : 3;
    unsigned char b3c_hi : 5;
    char pad3d[0x27];
    u32 f64;
};
struct G40ac {
    char pad0[0xba4];
    int f_ba4;
    int fa8;
};
struct G594c {
    char pad0[0x52];
    u16 f52;
    char pad54[4];
    u16 f58;
};
extern struct G4f4c data_02104e6c;
extern signed char data_02104b98[];
extern char data_02104b9a[];
extern struct G594c data_0210586c;
extern char data_021058a9[];
extern struct G40ac data_02103fcc;
extern char data_ov004_02209aa8[];
extern char data_ov004_02209ab0[];
extern char data_ov004_02209ad0[];
extern char data_ov004_02209aec[];
extern char data_ov004_02209b08[];
extern void func_02001ba8(void *, int, int);
extern void func_02001d48(int);
extern int func_02006af4(char *);
extern int func_02006bf0(char *, int, int);
extern void Task_Invoke(int);
extern int func_0201d428(Obj *o);
extern int func_0201e564(Obj *o);
extern char *func_0202c06c(int id);
extern int func_020347f4(void);
extern int OS_SPrintf(char *, char *, ...);
extern void func_0209445c(void *, int, int);
extern int func_020a9698(char *, char *, ...);
extern void func_ov004_021cdc58(int, char *);

void func_ov004_021cddf0(int player) {
    char pal[32];
    char name[32];
    char buf[32];
    Obj o;
    Ov004Scene *c = &data_ov004_0220b2a0;
    int r5;
    u32 v;
    int w;
    if (player == 0) {
        func_02001ba8(pal, 0x7fff, 0x1ce7);
        func_0209445c(pal, 0x05000300, 0x20);
    }
    if (c->panelTimer[player] > 0) return;
    if (player == 0) {
        func_02001d48(data_02104e6c.b3c_lo);
        func_ov004_021cdc58(0, data_021058a9);
    } else {
        func_02001d48(data_02104b98[func_020347f4()]);
        func_ov004_021cdc58(1, data_02104b9a + func_020347f4() * 0x1a);
    }
    func_02001d48(data_02104e6c.f4);
    if (c->unk40 != 0 && c->screen == 1) {
        if (player != 0) r5 = data_02103fcc.f_ba4;
        else r5 = data_0210586c.f58;
        func_020a9698(name, data_ov004_02209aa8, func_0202c06c(0x6c7), r5);
    } else {
        if (player != 0) r5 = data_02103fcc.f_ba4;
        else r5 = data_0210586c.f52;
        func_020a9698(name, data_ov004_02209aa8, func_0202c06c(0x6c6), r5);
    }
    func_ov004_021cdc58(player + 2, name);
    if (data_ov004_0220b2a0.unk44 != 0) {
        if (player == 0) {
            v = data_02104e6c.f64;
            OS_SPrintf(buf, data_ov004_02209ab0, (((v & 0x3e0) >> 5) - 1) * 10 + (v & 0x1f));
        } else if (data_02104b98[func_020347f4()] == 0) {
            OS_SPrintf(buf, data_ov004_02209ad0);
        } else {
            OS_SPrintf(buf, data_ov004_02209aec);
        }
    } else if (player == 0) {
        v = data_02104e6c.f64;
        OS_SPrintf(buf, data_ov004_02209ab0, (((v & 0x3e0) >> 5) - 1) * 10 + (v & 0x1f));
    } else {
        w = data_02103fcc.fa8;
        OS_SPrintf(buf, data_ov004_02209ab0, (((w & 0x3e0) >> 5) - 1) * 10 + (w & 0x1f));
    }
    if (func_02006af4(buf) == 0) OS_SPrintf(buf, data_ov004_02209b08);
    r5 = func_02006bf0(buf, 4, 0);
    func_0201d428(&o);
    o.resource = r5;
    o.f14 = 4;
    o.unkc = player * 0x1000 + 0x1400;
    o.flag14 = 1;
    o.unk10 = player != 0 ? -1 : 0x400;
    func_0201e564(&o);
    Task_Invoke(r5);
    c->panelTimer[player] = 0x10;
}
