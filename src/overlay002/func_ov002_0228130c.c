#include "game/ov002_duel.h"

extern unsigned int func_0202b878(int id);
extern unsigned int func_0202b8c0(int id);
extern int func_ov002_02281920(int a, int b);

int func_ov002_0228130c(int player, int id)
{
    int i;
    Ov002Slot *entry;
    if (func_0202b8c0(id) == 2) {
        return id != data_ov002_022cf16c.players[player & 1].slots[10].card.id;
    }
    if (func_0202b8c0(id) == 4) {
        if (func_0202b878(id) == 0x17) {
            if (func_ov002_02281920(player, 0x19a3)) return 1;
        } else {
            if (func_ov002_02281920(player, 0x19a4)) return 1;
        }
    }
    entry = &data_ov002_022cf16c.players[player & 1].slots[5];
    for (i = 5; i < 10; i++, entry++) {
        if (id == entry->card.id) return 0;
    }
    return 1;
}
