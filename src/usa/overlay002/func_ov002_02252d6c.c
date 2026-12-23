#include "../game/ov002_duel.h"

extern unsigned int func_0202b854(int id);
extern int func_0202e898(int id);
extern int func_0202e1e0(int x);
extern int func_ov002_021ca310(int arg0, int arg1);
extern int func_ov002_021b9ac0(Ov002CardWord *p);
extern void func_ov002_02253370(int player, int kind, int idx);
void func_ov002_02252d6c(int player, int arg1, unsigned int packed) {
    int other = (unsigned short)(packed >> 16);
    int id = (unsigned short)packed;
    int level = (int)func_0202b854(id);
    int type = func_0202e898(id);
    unsigned int idx = 0;
    unsigned int cnt = data_ov002_022cf08c.players[other & 1].graveCount;
    if (cnt > idx) {
        int card;
        Ov002CardWord *row = data_ov002_022cf08c.players[other & 1].grave;
        Ov002CardWord *own = data_ov002_022cf08c.players[player & 1].grave;
        Ov002Player *base = &data_ov002_022cf08c.players[other & 1];
        do {
            card = row->id;
            if (func_0202e1e0(card) != 0 && (int)func_0202b854(card) < level && type == func_0202e898(card) && func_ov002_021ca310(player, card) != 0 && func_ov002_021b9ac0(own) != 0)
                func_ov002_02253370(other, 14, idx);
            idx++;
            row++;
            own++;
        } while (idx < base->graveCount);
    }
}
