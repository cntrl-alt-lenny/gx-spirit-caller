#include "game/ov002_duel.h"

extern unsigned int func_0202b878(int id);
extern int func_0202e234(int x);
extern unsigned int func_ov002_021b00d0(unsigned int x);
extern int func_ov002_021c3cf0(int player);

int func_ov002_02281b5c(int player, int slot) {
    unsigned int i;
    int a = 0;
    int b = 0;
    int id;
    int result;
    Ov002CardWord *entry;
    Ov002Player *row;
    if (func_ov002_021c3cf0(player)) {
        unsigned int kind = func_0202b878(data_ov002_022cf16c.players[player & 1].hand[slot].id);
        if (kind == 22) return 1;
        if (kind == 23) return 2;
        return 0;
    }

    i = 0;
    if (data_ov002_022cf16c.players[player & 1].handCount > i) {
    row = &data_ov002_022cf16c.players[player & 1];
    entry = row->hand;
    do {
        if (i < (row->handCount + 1) / 2) {
            id = entry->id;
            if (func_0202e234(id)) a++;
            else if (func_0202b878(id) == 22) b++;
        } else {
            if (func_ov002_021b00d0(2)) a++;
            else b++;
        }
        i++; entry++; } while (i < row->handCount);
    }
    result = (int)func_ov002_021b00d0(data_ov002_022cf16c.players[player & 1].handCount);
    return (result >= a) + (result >= a + b);
}
