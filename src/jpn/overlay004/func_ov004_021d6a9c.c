/* func_ov004_021d6a9c: leave the opponent screens. Saves what changed, clears
 * both screens' palettes and starts whatever nextScreen asks for: the duel (5),
 * another overlay (9, 10), or nothing. */
#include "../game/ov004_core.h"
#include <nitro/gx.h>
#include <nitro/mi.h>

/* The parts of the save data and of the session state that this function uses.
 * The session state is one object: func_02006378 clears all 0xe70 bytes of it. */
typedef struct {
    char pad0[0xa54];
    u32 unka54;
    int unka58;
    u32 unka5c;
    u32 points;             /* 0xa60: what func_ov004_021d2b60 compares a cost with */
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

extern Save data_02104e6c;
extern Session data_02103fcc;
extern char data_ov004_02209e5c[4];
extern char data_ov004_02291388[];

extern void *__memcpy(void *dst, const void *src, unsigned long n);
extern int func_02000ef8(void);
extern void func_020057c0(void *callback);
extern void func_020057e4(void (*callback)(void));
extern void func_020068fc(void);
extern void func_02007188(int a, int b, int callback);
extern int func_0200886c(void);
extern int func_02009478(void *records);
extern int func_020125e8(void);
extern void *func_0201cfec(void);
extern void func_0201cffc(void *mode);
extern char *func_0202c06c(int id);
extern void func_0208e2f4(u16 *reg, int planes, int brightness);
extern int func_ov004_021d6330(Ov004Record *record);
extern void func_ov004_021d637c(Ov004Record *out);
extern int func_ov004_021d86ac(void *dialog, char *text, int n);
extern void func_ov004_021d8be4(void *dialog);
extern int func_ov004_021d8c30(void *dialog);
extern int func_ov006_021b21c8(void);
extern int Ov023_RunNameEntryScene(void);

int func_ov004_021d6a9c(void) {
    Ov004Scene *s = &data_ov004_0220b2a0;

    GXx_SetMasterBrightness_((u16 *)0x0400006c, 0);
    GXx_SetMasterBrightness_((u16 *)0x0400106c, 0);
    func_0208e2f4((u16 *)0x04000050, 0x3f, -16);
    func_0208e2f4((u16 *)0x04001050, 0x3f, -16);
    if (data_ov004_0220b2a0.recordsChanged || (s->nextScreen == 5 && s->lastScreen == 1)) {
        u32 layers = (*(volatile u32 *)0x04001000 & 0x1f00) >> 8;
        *(volatile u32 *)0x04001000 = (*(volatile u32 *)0x04001000 & ~0x1f00) | ((layers & ~0x14) << 8);
        func_0208e2f4((u16 *)0x04001050, 0x1c, -16);
        func_ov004_021d86ac(data_ov004_02291388, func_0202c06c(0xe8), 1);
        if (s->nextScreen == 5 && s->lastScreen == 1) {
            data_02103fcc.unke68 = data_02104e6c.unka5c >= 100 ? 100 : data_02104e6c.unka5c;
            data_02103fcc.unke6a = data_02104e6c.unka54 >= 100 ? 100 : data_02104e6c.unka54;
            data_02103fcc.points = data_02104e6c.points >= 100 ? 100 : data_02104e6c.points;
            data_02104e6c.unka5c -= data_02103fcc.unke68;
            data_02104e6c.unka54 -= data_02103fcc.unke6a;
            data_02104e6c.points -= data_02103fcc.points;
            func_0200886c();
        }
        if (s->recordsChanged) {
            func_ov004_021d637c(0);
            func_02009478(s->records);
            s->recordsChanged = 0;
        }
        func_ov004_021d8be4(data_ov004_02291388);
        func_0208e2f4((u16 *)0x04001050, 0x3f, -16);
    }
    func_020057e4(0);
    func_ov004_021d8c30(data_ov004_02291388);
    func_020068fc();
    MIi_CpuClearFast(0, (void *)0x05000000, 0x400);
    MIi_CpuClearFast(0, (void *)0x05000400, 0x400);
    data_02103fcc.recordIndex = -1;
    switch (s->nextScreen) {
    case 5:
        data_02103fcc.recordIndex = func_ov004_021d6330(&s->opponent);
        data_02103fcc.stage = data_02103fcc.seed % 18;
        data_02103fcc.linked = (int)func_0201cfec() == 2;
        data_02103fcc.unkb9c = 0;
        if (s->lastScreen == 1) {
            int other;
            data_02103fcc.recordIndex = -1;
            other = 1 - data_02103fcc.side;
            data_02103fcc.language[other] = 0;
            __memcpy(data_02103fcc.name[other], data_ov004_02209e5c, 3);
        }
        func_020057c0(func_020125e8);
        return 0;
    case 9:
        func_02007188(5, 6, (int)func_ov006_021b21c8);
        func_0201cffc((void *)3);
        return 0;
    case 10:
        func_02007188(5, 23, (int)Ov023_RunNameEntryScene);
        func_0201cffc((void *)6);
        return 0;
    default:
        func_0201cffc(0);
        return func_02000ef8() == 0;
    }
}
