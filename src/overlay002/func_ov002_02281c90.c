#include "game/ov002_duel.h"

extern unsigned int func_0202b878(int id);
extern int func_0202e234(int x);
extern int func_ov002_021ba5e0(int idx);
extern int func_ov002_021ba654(unsigned int a, unsigned int b);

int func_ov002_02281c90(unsigned int player) {
    unsigned int i;
    int a = 0;
    int b = 0;
    int c = 0;

    int id;
    Ov002CardWord *entry;
    i = 0;
    if (data_ov002_022cf16c.players[player & 1].graveCount > i) {
        entry = data_ov002_022cf16c.players[player & 1].grave;
        do {
            id = entry->id;
            if (func_0202e234(id)) a++;
            else if (func_0202b878(id) == 22) b++;
            else c++;
            i++;
            entry++;
        } while (i < data_ov002_022cf16c.players[player & 1].graveCount);
    }
    if (b > a && b >= c) {
        if (func_ov002_021ba654(player, 22)) return 1;
    }
    if (c > a || !func_ov002_021ba5e0(player)) return 2;
    return 0;
}
