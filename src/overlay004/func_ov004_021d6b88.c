/* func_ov004_021d6b88: leave the opponent screens. Saves what changed, clears
 * both screens' palettes and starts whatever nextScreen asks for: the duel (5),
 * another overlay (9, 10), or nothing. */
#include "game/ov004_core.h"

/* The parts of the save data and of the session state that this function uses.
 * The session state is one object: func_02006394 clears all 0xe70 bytes of it. */
typedef struct {
    char pad0[0xa54];
    u32 unka54;
    int unka58;
    u32 unka5c;
    u32 points;             /* 0xa60: what func_ov004_021d2c40 compares a cost with */
} Save;
typedef struct {
    char pad0[0xb84];
    u32 stage;              /* 0xb84 */
    int linked;             /* 0xb88 */
    char padb8c[0x10];
    int unkb9c;
    char padba0[0xc];
    int recordIndex;        /* 0xbac */
    char padbb0[0x52];
    u8 language[2];         /* 0xc02: one per player */
    char name[2][0x1a];     /* 0xc04 */
    u32 seed;               /* 0xc38 */
    int side;               /* 0xc3c: which player this console is */
    char padc40[0x228];
    u16 unke68;             /* these three are moved here from the save data */
    u16 unke6a;
    u16 points;             /* 0xe6c */
} Session;

extern Save data_02104f4c;
extern Session data_021040ac;
extern char data_ov004_0220a0bc[4];
extern char data_ov004_022915e8[];

extern void *__memcpy(void *dst, const void *src, unsigned long n);
extern int func_02000ef8(void);
extern void func_020057dc(void *callback);
extern void func_02005800(void (*callback)(void));
extern void func_02006918(void);
extern void func_020071a4(int a, int b, int callback);
extern int func_02008888(void);
extern int func_02009494(void *records);
extern int func_0201261c(void);
extern void *func_0201d040(void);
extern void func_0201d050(void *mode);
extern char *func_0202c0c0(int id);
extern void func_0208c884(u16 *reg, int value);
extern void func_0208e2f4(u16 *reg, int planes, int brightness);
extern void func_02094504(int value, void *dest, int size);
extern int func_ov004_021d641c(Ov004Record *record);
extern void func_ov004_021d6468(Ov004Record *out);
extern int func_ov004_021d8798(void *dialog, char *text, int n);
extern void func_ov004_021d8cd0(void *dialog);
extern int func_ov004_021d8d1c(void *dialog);
extern int func_ov006_021b22c8(void);
extern int func_ov023_021b2314(void);

int func_ov004_021d6b88(void) {
    Ov004Scene *s = &data_ov004_0220b500;

    func_0208c884((u16 *)0x0400006c, 0);
    func_0208c884((u16 *)0x0400106c, 0);
    func_0208e2f4((u16 *)0x04000050, 0x3f, -16);
    func_0208e2f4((u16 *)0x04001050, 0x3f, -16);
    if (data_ov004_0220b500.recordsChanged || (s->nextScreen == 5 && s->lastScreen == 1)) {
        u32 layers = (*(volatile u32 *)0x04001000 & 0x1f00) >> 8;
        *(volatile u32 *)0x04001000 = (*(volatile u32 *)0x04001000 & ~0x1f00) | ((layers & ~0x14) << 8);
        func_0208e2f4((u16 *)0x04001050, 0x1c, -16);
        func_ov004_021d8798(data_ov004_022915e8, func_0202c0c0(0xe8), 1);
        if (s->nextScreen == 5 && s->lastScreen == 1) {
            data_021040ac.unke68 = data_02104f4c.unka5c >= 100 ? 100 : data_02104f4c.unka5c;
            data_021040ac.unke6a = data_02104f4c.unka54 >= 100 ? 100 : data_02104f4c.unka54;
            data_021040ac.points = data_02104f4c.points >= 100 ? 100 : data_02104f4c.points;
            data_02104f4c.unka5c -= data_021040ac.unke68;
            data_02104f4c.unka54 -= data_021040ac.unke6a;
            data_02104f4c.points -= data_021040ac.points;
            func_02008888();
        }
        if (s->recordsChanged) {
            func_ov004_021d6468(0);
            func_02009494(s->records);
            s->recordsChanged = 0;
        }
        func_ov004_021d8cd0(data_ov004_022915e8);
        func_0208e2f4((u16 *)0x04001050, 0x3f, -16);
    }
    func_02005800(0);
    func_ov004_021d8d1c(data_ov004_022915e8);
    func_02006918();
    func_02094504(0, (void *)0x05000000, 0x400);
    func_02094504(0, (void *)0x05000400, 0x400);
    data_021040ac.recordIndex = -1;
    switch (s->nextScreen) {
    case 5:
        data_021040ac.recordIndex = func_ov004_021d641c(&s->opponent);
        data_021040ac.stage = data_021040ac.seed % 18;
        data_021040ac.linked = (int)func_0201d040() == 2;
        data_021040ac.unkb9c = 0;
        if (s->lastScreen == 1) {
            int other;
            data_021040ac.recordIndex = -1;
            other = 1 - data_021040ac.side;
            data_021040ac.language[other] = 0;
            __memcpy(data_021040ac.name[other], data_ov004_0220a0bc, 3);
        }
        func_020057dc(func_0201261c);
        return 0;
    case 9:
        func_020071a4(5, 6, (int)func_ov006_021b22c8);
        func_0201d050((void *)3);
        return 0;
    case 10:
        func_020071a4(5, 23, (int)func_ov023_021b2314);
        func_0201d050((void *)6);
        return 0;
    default:
        func_0201d050(0);
        return func_02000ef8() == 0;
    }
}
