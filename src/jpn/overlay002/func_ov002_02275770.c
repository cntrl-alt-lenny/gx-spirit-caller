#include "../game/ov002_duel.h"
#include "../game/ov002_selection.h"

extern int Card_GetType(int id);
extern int Ov002_IsTrapMonster(int a0, int a1);
extern int func_ov002_021c22cc(int a0, int a1);

int func_ov002_02275770(int a0, int a1, int a2) {
    int idx = a1 + a2;
    int id;
    if (a0 != data_ov002_022cd220.player)
        return 0;
    if (idx > 10)
        return 0;
    id = data_ov002_022cf08c.players[a0 & 1].slots[idx].card.id;
    if (id == 0)
        return 0;
    if (data_ov002_022cf08c.players[a0 & 1].slots[idx].active == 0)
        return 0;
    if (Card_GetType(id) != 0x17)
        return 0;
    if (idx >= 5 || Ov002_IsTrapMonster(a0, idx) != 0) {
        if (func_ov002_021c22cc(a0, idx) != 0)
            return 0x800;
    }
    return 0;
}
