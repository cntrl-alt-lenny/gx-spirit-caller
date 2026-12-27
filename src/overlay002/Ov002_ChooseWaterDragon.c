#include "game/ov002_areas.h"

/* Ov002_ChooseWaterDragon: gate on Ov002_CanActivateEffect(self, arg1) [implicit
 * pass-through 2nd param, same pattern as Ov002_ResolveAnte's case 0x80],
 * then run a 2-iteration loop and one fixed (i=0) tail block, each computing
 * a composite index from two Ov002_GetListCard(i) pointer reads (same
 * "(b<<2)>>24<<1 + (a<<18)>>31" formula shape as Ov002_ChooseListCopyThenEffectTargets's
 * case 2) and forwarding it to Ov002_AddListTarget.
 */
typedef unsigned short u16;
typedef unsigned int u32;

struct S {
    u16 f_0;
    u16 bit0 : 1;
    u16 rest : 15;
};

extern int Ov002_CanActivateEffect(struct S *effect, int context);
extern void *Ov002_GetListCard(int index);
extern void Ov002_AddListTarget(struct S *self, int arg1, int arg2, int arg3);
extern int Ov002_ListCards(int player, int card, int filter);

int Ov002_ChooseWaterDragon(struct S *self, int arg1) {
    int i;

    if (Ov002_CanActivateEffect(self, arg1) == 0) return -1;

    Ov002_ListCards(self->bit0, self->f_0, 0x194f);

    for (i = 0; i < 2; i++) {
        int *ptr_a = Ov002_GetListCard(i);
        int *ptr_b = Ov002_GetListCard(i);
        u32 b_val = (u32)*ptr_b;
        u32 a_val = (u32)*ptr_a;
        u32 idx = (a_val << 18 >> 31) + (((b_val << 2) >> 24) << 1);
        Ov002_AddListTarget(self, self->bit0, GRAVE, idx);
    }

    Ov002_ListCards(self->bit0, self->f_0, 0x1950);
    {
        int *ptr_c = Ov002_GetListCard(0);
        int *ptr_d = Ov002_GetListCard(0);
        u32 a_val = (u32)*ptr_c;
        u32 b_val = (u32)*ptr_d;
        u32 idx = (a_val << 18 >> 31) + (((b_val << 2) >> 24) << 1);
        Ov002_AddListTarget(self, self->bit0, GRAVE, idx);
    }
    return 1;
}
