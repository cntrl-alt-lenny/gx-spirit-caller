#include "game/ov004_core.h"

struct state_t;
struct Dims02001e94;
typedef struct Obj {
    int resource;
    int unused;
    int dest;
    int offset;
    u16 size;
    u16 pad;
    union { u16 flags; struct { u16 layer:4, enabled:1, rest14:11; } f; };
    u16 pad2;
    union { u32 settings; struct { u32 px:7, py:7, mode:3, rest18:15; } s; };
    u32 dimensions;
    int tail[2];
} Obj;
typedef struct {
    u32 first;
    u32 mode:3, rest:29;
    char pad[0xa34];
    unsigned char language:3;
} Settings;
extern char data_ov004_02209e10[], data_ov004_02209e28[], data_ov004_02209e44[], data_ov004_02209e60[], data_ov004_02209e70[], data_ov004_02209e88[], data_ov004_02209ea0[];
extern Settings data_02104f4c;
extern char data_02102c90[];
extern signed char data_02104c78[];
extern char data_02104c7a[][0x1a];
extern char data_02105989[];
extern void func_02001bc8(unsigned short *out, unsigned short c1, unsigned short c2);
extern void func_02001d0c(void *p, int a, int b);
extern void func_02001d68(int arg);
extern void func_02001e94(void *p, unsigned short *dst, int val, int shift);
extern void func_02005088(void *a0, char *a1, int a2, int a3, int a4, int a5);
extern int func_020054a4(char *, int);
extern int func_02006c0c(void *, int, int);
extern void Task_Invoke(void *p);
extern int func_0201cfe0(void);
extern int func_0201d47c(Obj *o);
extern int func_0201d760(int arg);
extern int func_0201e5b8(Obj *o);
extern char *func_0202c0c0(int id);
extern void *func_0208dd9c(void);
extern void *Vram_GetBankBaseE(void);
extern int func_0208e014(void);
extern void *func_0208e1ac(void);
extern void func_02094504(int, void *, int);
extern void func_02094550(int *src, int *dst, unsigned int count);
extern void func_ov004_021c9fcc(void *rec, int a, int b, int c, int d);
extern void func_ov004_021cfbec(int id, int flag);
extern void func_ov004_021cfc64(int slot, char *text);
extern void func_ov004_021cfe08(void);
extern void func_ov004_021d0530(int id);
extern void func_ov004_021d05f4(int enable);
static inline void layers(volatile u32 *reg, u32 mask, int on) {
    u32 bits = (*reg & 0x1f00) >> 8;
    if (on) *reg = (*reg & ~0x1f00) | ((bits | mask) << 8);
    else *reg = (*reg & ~0x1f00) | ((bits & ~mask) << 8);
}
static inline void showItems(Ov004Scene *b) {
    int j, i;
    func_ov004_021cfbec(20, 0);
    for (i = 0; i < 2; i++) {
        /* b->cardCount[i] (offset 0x3c0c); the member form changes the code. */
        for (j = 0; j < ((int *)b + i)[0xf03]; j++)
            func_ov004_021cfbec(j + i * 10, b->cards[i][j]);
    }
}
void func_ov004_021d06ac(void) {
    Obj a, c, d;
    u16 pal[16];
    Obj e;
    u16 pal2[16];
    int h;
    Ov004Scene *b = &data_ov004_0220b500;
    int i;
    int base;
    char *text;
    for (i = 0; i < 2; i++) {
        b->selectedCard[i] = 0;
        b->unk3c6c[i] = 0;
        b->unk3c74[i] = 0;
        b->unk3c7c = 0;
    }
    b->cursor = 0;
    b->cursorRow = b->cardCount[0] <= 0 ? 2 : 0;
    func_ov004_021cfe08();
    *(volatile u16 *)0x0400000e = (*(volatile u16 *)0x0400000e & ~3) | 3;
    *(volatile u32 *)0x0400001c = 0;
    *(volatile u16 *)0x0400000e = (*(volatile u16 *)0x0400000e & 0x43) | 0xd88;
    func_0201d47c(&a);
    a.resource = func_02006c0c(data_ov004_02209e10, 4, 0);
    a.flags = (a.flags & ~0xf) | 3;
    a.offset = 0x1800;
    a.dest = (int)b->tiles;
    a.settings = (a.settings & ~0x1c000) | 0xc000;
    a.flags |= 0x10;
    a.size = 0;
    func_0201e5b8(&a);
    Task_Invoke((void *)a.resource);
    func_02094550((int *)(b->tiles), (int *)func_0208e014(), 0x600);
    func_0201d47c(&a);
    a.resource = func_02006c0c(data_ov004_02209e28, 4, 0);
    a.f.layer = 3;
    a.offset = 0;
    a.dest = (int)(b->cardTiles[0]);
    a.s.mode = 3;
    a.f.enabled = 1;
    a.size = 0x200;
    func_0201e5b8(&a);
    Task_Invoke((void *)a.resource);
    func_0201d47c(&a);
    a.resource = func_02006c0c(data_ov004_02209e44, 4, 0);
    a.flags = (a.flags & ~0xf) | 3;
    a.offset = 0xc00;
    a.dest = (int)(b->cardTiles[1]);
    a.settings = (a.settings & ~0x1c000) | 0xc000;
    a.flags |= 0x10;
    a.size = 0x400;
    func_0201e5b8(&a);
    Task_Invoke((void *)a.resource);
    layers((volatile u32 *)0x04000000, 8, 1);
    if (data_ov004_0220b500.unk44) {
        b->fade = 0;
        func_ov004_021c9fcc(&b->sprites, (int)data_ov004_02209e60, 2, 0xc00, 1);
        showItems(b);
        return;
    }
    layers((volatile u32 *)0x04001000, 7, 0);
    *(volatile u16 *)0x0400100c = (*(volatile u16 *)0x0400100c & ~3) | 3;
    *(volatile u32 *)0x04001018 = 0;
    *(volatile u16 *)0x0400100c = (*(volatile u16 *)0x0400100c & 0x43) | 0x48c;
    func_0201d47c(&c);
    c.resource = func_02006c0c(data_ov004_02209e70, 4, 0);
    c.flags = (c.flags & ~0xf) | 7;
    c.offset = 0x40;
    c.dest = 0;
    c.settings = (c.settings & ~0x1c000) | 0x8000;
    c.flags |= 0x10;
    c.size = 0;
    func_0201e5b8(&c);
    Task_Invoke((void *)c.resource);
    *(volatile u16 *)0x0400100e = (*(volatile u16 *)0x0400100e & ~3) | 3;
    *(volatile u32 *)0x0400101c = 0;
    *(volatile u16 *)0x0400100e = (*(volatile u16 *)0x0400100e & 0x43) | 0x604;
    func_02094504(0, func_0208dd9c(), 0x40);
    h = func_02006c0c(data_ov004_02209e88, 4, 0);
    func_0201d47c(&d);
    d.resource = h;
    d.flags = (d.flags & ~0xf) | 8;
    d.offset = 0x40;
    d.dest = 0;
    d.size = 0x100;
    func_0201e5b8(&d);
    Task_Invoke((void *)h);
    func_02001bc8(pal, 0x7fff, 0x3128);
    func_02094550((int *)pal, (int *)0x05000400, 0x20);
    func_02001bc8(pal, 0x3040, 0x7fff);
    func_02094550((int *)pal, (int *)0x05000420, 0x20);
    *(volatile u16 *)0x0400100a = (*(volatile u16 *)0x0400100a & ~3) | 2;
    *(volatile u32 *)0x04001014 = 0;
    *(volatile u16 *)0x0400100a = (*(volatile u16 *)0x0400100a & 0x43) | 0x208;
    func_02094504(0, func_0208e1ac(), 0x800);
    func_02001d0c(data_02102c90, 0x12, 3);
    func_02094504(0, (char *)Vram_GetBankBaseE() + 0x20, 0x6c0);
    func_02001d68(data_02104c78[func_0201cfe0()]);
    text = data_02104c7a[func_0201cfe0()];
    base = (int)Vram_GetBankBaseE();
    func_02005088(data_02102c90, text, base + 0x20, (int)(128 - func_020054a4(text, 12)) / 2 + 1, 1, 12);
    func_02001e94(data_02102c90, (u16 *)((char *)func_0208e1ac() + 0x5e), 1, 0);
    func_02001d0c(data_02102c90, 0x12, 3);
    func_02094504(0, (char *)Vram_GetBankBaseE() + 0x6e0, 0x6c0);
    func_02001d68(data_02104f4c.language);
    /* Without the int cast this does not match. */
    text = (char *)(int)data_02105989;
    base = (int)Vram_GetBankBaseE();
    func_02005088(data_02102c90, text, base + 0x6e0, (128 - func_020054a4(text, 12)) / 2 + 3, 5, 12);
    func_02001e94(data_02102c90, (u16 *)func_0208e1ac() + 0x281, 0x37, 0);
    func_02001d68(data_02104f4c.mode);
    func_ov004_021d0530((b->cursorRow ? 9 : 12) + 0x3b6);
    layers((volatile u32 *)0x04001000, 14, 1);
    h = func_02006c0c(data_ov004_02209ea0, 4, 0);
    func_0201d47c(&e);
    e.resource = h;
    e.flags = (e.flags & ~0xf) | 9;
    e.offset = 0;
    e.dest = 0;
    e.size = 0x20;
    func_0201e5b8(&e);
    func_02094550((int *)func_0201d760(h), (int *)b->palette, 0x20);
    Task_Invoke((void *)h);
    func_ov004_021c9fcc(&b->sprites, (int)data_ov004_02209e60, 2, 0xc80, 1);
    func_02001bc8(pal2, 0x3040, 0x7fff);
    func_02094550((int *)pal2, (int *)0x05000640, 0x20);
    func_ov004_021cfc64(0, func_0202c0c0(0x3be));
    showItems(b);
    func_ov004_021d05f4(1);
}
