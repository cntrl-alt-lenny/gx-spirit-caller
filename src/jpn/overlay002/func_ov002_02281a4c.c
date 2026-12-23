#include "../game/ov002_duel.h"

extern unsigned int func_0202b824(int id);
extern int func_0202e1e0(int x);
extern unsigned int func_ov002_021afff0(unsigned int x);
extern int func_ov002_021c3c10(int player);

int func_ov002_02281a4c(int player, int slot) {
    unsigned int i;
    int a = 0;
    int b = 0;
    int id;
    int result;
    Ov002CardWord *entry;
    Ov002Player *row;
    if (func_ov002_021c3c10(player)) {
        unsigned int kind = func_0202b824(data_ov002_022cf08c.players[player & 1].hand[slot].id);
        if (kind == 22) return 1;
        if (kind == 23) return 2;
        return 0;
    }

    i = 0;
    if (data_ov002_022cf08c.players[player & 1].handCount > i) {
    row = &data_ov002_022cf08c.players[player & 1];
    entry = row->hand;
    do {
        if (i < (row->handCount + 1) / 2) {
            id = entry->id;
            if (func_0202e1e0(id)) a++;
            else if (func_0202b824(id) == 22) b++;
        } else {
            if (func_ov002_021afff0(2)) a++;
            else b++;
        }
        i++; entry++; } while (i < row->handCount);
    }
    result = (int)func_ov002_021afff0(data_ov002_022cf08c.players[player & 1].handCount);
    return (result >= a) + (result >= a + b);
}
