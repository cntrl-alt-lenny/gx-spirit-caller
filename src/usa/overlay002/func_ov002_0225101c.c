#include "../game/ov002_duel.h"

extern unsigned int func_0202b824(int id);
extern unsigned int func_0202b86c(int id);
extern int func_ov002_021b8ea0(int arg0);
extern int func_ov002_021bcf50(int self);
extern void func_ov002_02253370(int player, int kind, int idx);
void func_ov002_0225101c(int a) {
    int player = a & 1;
    u32 i = 0;
    Ov002CardWord *p;
    Ov002Player *base;
    if (i < data_ov002_022cf08c.players[player].deckCount) {
        base = &data_ov002_022cf08c.players[(u32)player];
        p = base->deck;
        do {
            int id = p->id;
            if (func_0202b824(id) == 0x16 && func_ov002_021b8ea0(id) == 0) {
                if (func_ov002_021bcf50(a) >= 0 || func_0202b86c(id) == 2)
                    func_ov002_02253370(a, 13, i);
            }
            i++;
            p++;
        } while (i < base->deckCount);
    }
}
