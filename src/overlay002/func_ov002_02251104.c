#include "game/ov002_duel.h"

extern unsigned int func_0202b878(int id);
extern unsigned int func_0202b8c0(int id);
extern int func_ov002_021b8f80(int arg0);
extern int func_ov002_021bd030(int self);
extern void func_ov002_02253458(int player, int kind, int idx);
void func_ov002_02251104(int a) {
    int player = a & 1;
    u32 i = 0;
    Ov002CardWord *p;
    Ov002Player *base;
    if (i < data_ov002_022cf16c.players[player].deckCount) {
        base = &data_ov002_022cf16c.players[(u32)player];
        p = base->deck;
        do {
            int id = p->id;
            if (func_0202b878(id) == 0x16 && func_ov002_021b8f80(id) == 0) {
                if (func_ov002_021bd030(a) >= 0 || func_0202b8c0(id) == 2)
                    func_ov002_02253458(a, 13, i);
            }
            i++;
            p++;
        } while (i < base->deckCount);
    }
}
