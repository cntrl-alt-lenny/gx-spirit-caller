#include "../game/ov004_core.h"
#include <nitro/mi.h>
#include <nitro/g2.h>

typedef struct { u32 a,b; char pad8[0x14]; u32 low8:8; u32 :24; char pad20[4]; u32 :17; u32 mid4:4; u32 :11; char tail[12]; } state_t;
typedef struct { u32 f0,f4,f8,fc; u16 f10,f12; u16 f14:4, flag:1, rest:11; u16 f16; u32 px:7,py:7,mode:3,rest18:15; u32 a:8; u32 b:8; u32 :16; u32 f20,f24; } Obj;
typedef struct { unsigned int f_0,f_4; } Dims02001e94;
#define DB_DISPCNT (*(volatile u32 *)0x04001000)
static inline void layers(u32 mask, int on) {
    u32 bits = (DB_DISPCNT & 0x1f00) >> 8;
    if (on) DB_DISPCNT = (DB_DISPCNT & ~0x1f00) | ((bits | mask) << 8);
    else DB_DISPCNT = (DB_DISPCNT & ~0x1f00) | ((bits & ~mask) << 8);
}
extern char data_ov004_02209f2c[], data_ov004_02209f44[], data_ov004_02291388[];
extern state_t data_02102bb0;
extern void func_02001ba8(u16 *, u16, u16);
extern void func_02001cec(state_t *, int, int);
extern void func_02001e74(Dims02001e94 *, u16 *, int, int);
extern void func_02004f3c(state_t *, const char *, void *, int, int, int);
extern int func_02005488(const char *, int);
extern void *func_02006bf0(void *, int, int);
extern void Task_Invoke(void *);
extern int func_0201d428(Obj *);
extern int func_0201e564(Obj *);
extern const char *func_0202c06c(int);
extern void func_ov004_021c9e10(int);
extern void func_ov004_021c9eec(void *, int, int, int, int);
extern void func_ov004_021cddf0(int);
extern int func_ov004_021d855c(char *);
extern int func_ov004_021d86ac(void *, const char *, int);
void func_ov004_021d9204(void) {
    u16 pal[16];
    Obj obj;
    void *task;
    char *vram;
    int i;
    Ov004Scene *menu = &data_ov004_0220b2a0;
    Ov004SpriteSheet *rec = &data_ov004_0220b2a0.sprites;
    func_ov004_021cddf0(0);
    layers(15, 0);
    func_02001ba8(pal, 0x3860, 0x779b);
    MIi_CpuCopyFast((int *)pal, (int *)0x05000400, 32);
    *(volatile u16 *)0x0400100c = (*(volatile u16 *)0x0400100c & ~3) | 1;
    *(volatile u32 *)0x04001018 = 0;
    *(volatile u16 *)0x0400100c = (*(volatile u16 *)0x0400100c & 0x43) | 0x408;
    MIi_CpuClearFast(0, (void *)G2S_GetBG2CharPtr(), 32);
    MIi_CpuClearFast(0, (void *)G2S_GetBG2ScrPtr(), 0x800);
    *(volatile u16 *)0x0400100e = (*(volatile u16 *)0x0400100e & ~3) | 3;
    *(volatile u32 *)0x0400101c = 0;
    *(volatile u16 *)0x0400100e = (*(volatile u16 *)0x0400100e & 0x43) | 0x684;
    MIi_CpuClearFast(0, G2S_GetBG3CharPtr(), 64);
    task = func_02006bf0(data_ov004_02209f2c, 4, 0);
    func_0201d428(&obj);
    obj.f0 = (u32)task;
    obj.f14 = 8;
    obj.fc = 64;
    obj.f8 = 0;
    obj.mode = 3;
    obj.flag = 1;
    obj.f10 = 0;
    func_0201e564(&obj);
    Task_Invoke(task);
    layers(12, 1);
    func_ov004_021c9eec(rec, (int)data_ov004_02209f44, 2, 0xc00, 1);
    func_ov004_021d855c(data_ov004_02291388);
    func_02001cec(&data_02102bb0, 20, 12);
    vram = (char *)G2S_GetBG2CharPtr() + 0x1e20;
    MIi_CpuClearFast(0, vram, 0x1e00);
    for (i = 0; i < 2; i++) {
        const char *text = func_0202c06c(i + 226);
        int x = (160 - func_02005488(text, 12)) / 2;
        if (x <= 0) x = 0;
        func_02004f3c(&data_02102bb0, text, vram, x + 1, 29 + 26 * i, 12);
    }
    func_02001e74((Dims02001e94 *)&data_02102bb0, (u16 *)((char *)G2S_GetBG2ScrPtr() + 0x20c), 241, 0);
    menu->unk238 = 0;
    menu->unk230 = 0;
    menu->unk22c = 0;
    menu->unk228 = 0;
    menu->unk224 = 0;
    menu->unk234 = 0;
    menu->messageId = -1;
    if (menu->unk220) {
        func_ov004_021cddf0(1);
        func_ov004_021c9e10(225);
        menu->step = 5;
    } else {
        func_ov004_021c9e10(233);
        menu->step = 4;
        func_ov004_021d86ac(data_ov004_02291388, func_0202c06c(223), 0);
    }
}
