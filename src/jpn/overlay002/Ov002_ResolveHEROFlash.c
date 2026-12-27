#include "../game/ov002_duel.h"

typedef struct {
    u16 a;
    u16 b : 1;
    u16 pad : 15;
} Obj;

extern int Ov002_ResolveSummonDeckChoiceByPosition(Obj *effect);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Card_IsElementalHero(int id);
extern int Ov002_IsNormalMonsterInSlot(int a, int b);
extern int func_ov002_021d5918(Obj *o, int a, int b, unsigned short c,
                               unsigned short d, unsigned short e);

int Ov002_ResolveHEROFlash(Obj *o)
{
    int r = Ov002_ResolveSummonDeckChoiceByPosition(o);
    int i;
    if (r == 0) {
        for (i = 0; i <= 4; i++) {
            int t = Ov002_GetSlotCardId(o->b, i);
            if (t) {
                if (data_ov002_022cf08c.players[o->b & 1].slots[i].active) {
                    if (Card_IsElementalHero(t)) {
                        if (Ov002_IsNormalMonsterInSlot(o->b, i)) {
                            func_ov002_021d5918(o, o->b, i, o->a, 2, 0);
                        }
                    }
                }
            }
        }
    }
    return r;
}
