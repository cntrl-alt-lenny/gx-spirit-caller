#include <nitro/gx.h>

extern void Ov008_FreeInfo(void);
extern void Ov008_FreeSprites(int *);
extern void GameText_Free(void), CardData_Free(void), PackText_Free(void);
extern void PlayerTitle_Unlock(int), PackShop_PlanDelivery(void), PackShop_TakeDelivery(void);
extern void G2x_SetPlaneBrightness(unsigned short *, int, int);
extern void Text_FreeFonts(void), Memory_FreeGroups(void);
extern int data_ov008_021b2c14[];
extern unsigned char gSave[];
struct State { char pad[12]; unsigned int mask; char pad2[0x554]; int flag; };
extern struct State gOv008_Shop;
struct Row { int a, score, b; unsigned short count; unsigned short c; int d, e; int f18, f1c, f20, f24, f28, f2c, f30; };
extern struct Row data_ov008_021b2670[];
struct Counter { char pad[0x50]; unsigned short count; };
extern struct Counter data_0210666c;
int Ov008_FinishPackShop(void) {
    int all = 1;
    int total;
    struct Row *row;
    int i;
    unsigned char *dst;
    unsigned int mask;
    *(volatile unsigned int *)0x04000000 &= ~0x1f00;
    *(volatile unsigned int *)0x04001000 &= ~0x1f00;
    Ov008_FreeInfo();
    Ov008_FreeSprites(data_ov008_021b2c14);
    GameText_Free(); CardData_Free(); PackText_Free();
    total = 0;
    mask = gOv008_Shop.mask;
    row = data_ov008_021b2670;
    dst = gSave;
    for (i = 0; i < 26; i++, dst += 0x1c) {
        if (mask & (1 << i)) {
            dst[0x156d] = row->count;
            *(int *)(dst + 0x1570) = row->f18;
            *(int *)(dst + 0x1574) = row->f1c;
            *(int *)(dst + 0x1578) = row->f20;
            *(int *)(dst + 0x157c) = row->f24;
            dst[0x156f] = row->f28;
            dst[0x1584] = row->score;
            if (row->count != 0) all = 0;
            if (row->score >= 100) total++;
            row++;
        }
    }
    if (all && gOv008_Shop.flag) {
        data_0210666c.count++;
        if (data_0210666c.count >= 10) PlayerTitle_Unlock(0);
        PackShop_PlanDelivery(); PackShop_TakeDelivery();
    }
    if (total >= 13) PlayerTitle_Unlock(1);
    G2x_SetPlaneBrightness((unsigned short *)0x04001050, 0, 0);
    *(volatile unsigned short *)0x0400104a &= ~0x3f00;
    *(volatile unsigned short *)0x0400104a &= ~0x3f;
    *(volatile unsigned int *)0x04001000 &= ~0xe000;
    GXx_SetMasterBrightness_((unsigned short *)0x0400006c, 0);
    GXx_SetMasterBrightness_((unsigned short *)0x0400106c, 0);
    Text_FreeFonts(); Memory_FreeGroups();
    return 1;
}



