#include "../game/ov002_duel.h"

struct Obj {
    u16 f0;
    u16 owner:1;
    u16 pad2:15;
    u16 f4;
    u16 pad6:8;
    u16 flag:8;
    u16 id;
};

extern int Ov002_GetSlotDefense(int a, int b);
int Ov002_FitsSlotSmashingGround(struct Obj *obj, int side, int index)
{
    if (index >= 5) return 0;
    if (side == obj->owner) return 0;
    if (data_ov002_022cf08c.players[side & 1].slots[index].card.id == 0) return 0;
    if (data_ov002_022cf08c.players[side & 1].slots[index].active == 0) return 0;
    if (obj->flag != 0) {
        return obj->id == Ov002_GetSlotDefense(side, index);
    }
    return 1;
}
