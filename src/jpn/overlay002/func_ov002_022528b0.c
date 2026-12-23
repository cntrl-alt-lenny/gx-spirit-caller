#include "../game/ov002_duel.h"

extern int func_0202e1e0(int x);
extern unsigned int func_0202b854(int id);
extern int func_0202f418(int x);
extern int func_ov002_021ca360(int arg0, int arg1);
extern void func_ov002_02253370(int player, int kind, int idx);
void func_ov002_022528b0(int player, int unused, int level) {
    int b0 = player & 1;
    unsigned int idx = 0;
    unsigned int cnt = data_ov002_022cf08c.players[b0].deckCount;
    if (cnt > idx) {
        Ov002CardWord *row = data_ov002_022cf08c.players[b0].deck;
        Ov002Player *base = &data_ov002_022cf08c.players[b0];
        do {
            int id = row->id;
            if (func_0202e1e0(id) != 0 && level == func_0202b854(id) && func_0202f418(id) != 0 && func_ov002_021ca360(player, id) != 0) {
                func_ov002_02253370(player, 13, idx);
            }
            idx++;
            row++;
        } while (idx < base->deckCount);
    }
}
