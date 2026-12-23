#include "game/ov002_duel.h"

extern int func_0202df78(int a, int b);
extern int func_ov002_021ca3f0(int arg0, int arg1);
extern void func_ov002_02253458(int player, int kind, int idx);
void func_ov002_02249090(int player, int arg1) {
    unsigned i;
    int target;
    Ov002CardWord *p;
    switch (arg1) {
    case 0x1232: target = 0x1117; break;
    case 0x12de: target = 0xfc9; break;
    }
    i = 0;
    if (data_ov002_022cf16c.players[player & 1].deckCount <= i) return;
    p = data_ov002_022cf16c.players[player & 1].deck;
    do {
        int id = p->id;
        if (func_0202df78(id, target) != 0 && func_ov002_021ca3f0(player, id) != 0)
            func_ov002_02253458(player, 13, i);
        i++;
        p++;
    } while (i < data_ov002_022cf16c.players[player & 1].deckCount);
}
