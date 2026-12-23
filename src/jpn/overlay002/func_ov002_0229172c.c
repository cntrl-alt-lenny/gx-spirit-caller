#include "../game/ov002_duel.h"

struct Obj183c {
    u16 f0;
    u16 player : 1;
    u16 _pad : 15;
};

extern int func_ov002_021ca1d8(int a);
extern int func_ov002_022574e0(struct Obj183c *obj, int player, int idx);
extern int func_02030538(int id);

int func_ov002_0229172c(struct Obj183c *obj)
{
    int i;

    if (func_ov002_021ca1d8(obj->player) == 0) {
        return 0;
    }
    for (i = 0; i <= 4; i++) {
        if (func_ov002_022574e0(obj, obj->player, i) != 0) {
            if (((data_ov002_022cf08c.players[obj->player & 1].slots[i].flags >> 22) & 1) + ((data_ov002_022cf08c.players[obj->player & 1].slots[i].flags >> 23) & 1) != 0) {
                if (func_02030538(data_ov002_022cf08c.players[obj->player & 1].slots[i].card.id) == 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
