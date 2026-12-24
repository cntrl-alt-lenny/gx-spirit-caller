#include "../game/ov002_duel.h"

struct Obj183c {
    u16 f0;
    u16 player : 1;
    u16 _pad : 15;
};

extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_EffectFitsSlot(struct Obj183c *obj, int player, int idx);
extern int Card_IsSpecialSummonOnly(int id);

int Ov002_AiUsesBeastSoulSwap(struct Obj183c *obj)
{
    int i;

    if (Ov002_CanSpecialSummon(obj->player) == 0) {
        return 0;
    }
    for (i = 0; i <= 4; i++) {
        if (Ov002_EffectFitsSlot(obj, obj->player, i) != 0) {
            if (((data_ov002_022cf08c.players[obj->player & 1].slots[i].flags >> 22) & 1) + ((data_ov002_022cf08c.players[obj->player & 1].slots[i].flags >> 23) & 1) != 0) {
                if (Card_IsSpecialSummonOnly(data_ov002_022cf08c.players[obj->player & 1].slots[i].card.id) == 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
