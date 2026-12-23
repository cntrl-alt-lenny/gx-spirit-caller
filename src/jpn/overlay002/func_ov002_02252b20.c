#include "../game/ov002_duel.h"

extern unsigned int func_0202b824(int id);
extern unsigned int func_0202b854(int id);
extern void func_ov002_02253370(int player, int kind, int idx);

void func_ov002_02252b20(int player) {
    int b0 = player & 1;
    unsigned int idx = 0;
    unsigned int cnt = data_ov002_022cf08c.players[b0].graveCount;
    if (cnt > idx) {
        Ov002CardWord *row = data_ov002_022cf08c.players[b0].grave;
        Ov002Player *base = &data_ov002_022cf08c.players[b0];
        do {
            int id = row->id;
            if (func_0202b824(id) == 1 && (int)func_0202b854(id) <= 3) {
                func_ov002_02253370(player, 14, idx);
            }
            idx++;
            row++;
        } while (idx < base->graveCount);
    }
}
