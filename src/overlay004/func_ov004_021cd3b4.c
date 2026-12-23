#include "game/ov004_core.h"

typedef struct {
    void *resource;
    u32 unk4, unk8, unkc;
    short unk10, unk12;
    u16 f14:4, flag14:1, rest14:11;
    u16 f16;
    u32 unk18, unk1c, unk20, unk24;
} Obj;
typedef struct { u32 attr; u16 tile; } Sprite;
typedef struct {
    char pad0[0xba8];
    int fba8;
    char padbac[0xbcd - 0xbac];
    signed char fbcd;
} G40ac;
typedef struct { u32 first; u32 mode:3; u32 rest:29; } G4f4c;

extern G40ac data_021040ac;
extern G4f4c data_02104f4c;
extern char data_02104c94[];
extern char data_ov004_02209cc8[];
extern int func_0208e0a0(void);
extern void func_02094550(void *src, void *dst, u32 count);
extern void func_02001d68(int arg);
extern void func_ov004_021cb63c(int index, int text, int width);
extern int OS_SPrintf(char *, const char *, ...);
extern void *func_02006c0c(void *path, int align, int flags);
extern int func_0201d47c(Obj *o);
extern int func_0201e5b8(Obj *o);
extern void Task_Invoke(void *p);
extern char *func_0202c0c0(int id);
extern Sprite *func_02005dac(int kind, int slot);
extern void func_ov004_021cb778(int x, int y, int tile, int pal, int width);
extern void func_ov004_021ca0a4(Ov004SpriteSheet *sheet, int a, int x, int y, void *p, int index);
extern void func_ov004_021cb568(int x, int y, int w, int h);
extern void func_02094504(int value, void *dest, int size);

void func_ov004_021cd3b4(void) {
    Ov004Scene *s = &data_ov004_0220b500;
    char name[32];
    Obj o;
    Sprite sprite;
    void *resource;
    int i;

    if (s->slide <= 0x100) return;

    if (s->unk74 != 0) {
        if (s->unk94 == 0) {
            func_02094550(s->cardTiles, (char *)func_0208e0a0() + 0x200, 0x280);
            func_02001d68(data_021040ac.fbcd);
            func_ov004_021cb63c(2, (int)data_02104c94, 0x80);
            OS_SPrintf(name, data_ov004_02209cc8, (((data_021040ac.fba8 & 0x3e0) >> 5) - 1) * 10 + (data_021040ac.fba8 & 0x1f));
            resource = func_02006c0c(name, 4, 0);
            func_0201d47c(&o);
            o.resource = resource;
            o.f14 = 9;
            o.unkc = 0x4080;
            o.flag14 = 1;
            o.unk10 = -1;
            func_0201e5b8(&o);
            Task_Invoke(resource);
            func_02001d68(data_02104f4c.mode);
            for (i = 0; i < 2; i++) {
                func_ov004_021cb63c(i + 3, (int)func_0202c0c0(i + 0x3bb), 0x80);
            }
        }
        sprite.attr = ((u32)((s->slide + 0x17) & 0x1ff) << 16) | (((0x81 - s->scroll) & 0xff) | 0x2000 | 0xc0000000);
        sprite.tile = 0x2881;
        *func_02005dac(2, 0) = sprite;
        func_ov004_021cb778(0x4e, 0x81 - s->scroll, 2, 2, 0x80);
        func_ov004_021ca0a4(&s->sprites, 2, 9, 0x63 - s->scroll, (void *)3, (s->action == 1 ? 1 : 0) + 0xf);
        func_ov004_021ca0a4(&s->sprites, 2, 0x75, 0x63 - s->scroll, (void *)3, (s->action == 2 ? 1 : 0) + 0xf);
        func_ov004_021cb778(-4, 0x68 - s->scroll, 3, 3, 0x80);
        func_ov004_021cb778(0x68, 0x68 - s->scroll, 4, 3, 0x80);
        if (s->selection == 0) {
            func_ov004_021cb568(9, 0x63 - s->scroll, 0x67, 0x18);
        } else if (s->selection == 1) {
            func_ov004_021cb568(0x75, 0x63 - s->scroll, 0x67, 0x18);
        }
        if (s->unk94 < 5) s->unk94++;
    } else if (s->unk94 > 0) {
        if (--s->unk94 == 0) {
            func_02094504(0, (char *)func_0208e0a0() + 0x200, 0x280);
        }
    }
    s->scroll = 0;
}
