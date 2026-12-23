#include "game/ov002_duel.h"

extern unsigned int func_0202b8a8(int id);
extern int func_0202e8ec(int id);
extern int func_0202e234(int x);
extern int func_ov002_021ca3f0(int arg0, int arg1);
extern int func_ov002_021b9ba0(Ov002CardWord *p);
extern void func_ov002_02253458(int player, int kind, int idx);
void func_ov002_02252e54(int player, int arg1, unsigned int packed) {
    int other = (unsigned short)(packed >> 16);
    int id = (unsigned short)packed;
    int level = (int)func_0202b8a8(id);
    int type = func_0202e8ec(id);
    unsigned int idx = 0;
    unsigned int cnt = data_ov002_022cf16c.players[other & 1].graveCount;
    if (cnt > idx) {
        int card;
        Ov002CardWord *row = data_ov002_022cf16c.players[other & 1].grave;
        Ov002CardWord *own = data_ov002_022cf16c.players[player & 1].grave;
        Ov002Player *base = &data_ov002_022cf16c.players[other & 1];
        do {
            card = row->id;
            if (func_0202e234(card) != 0 && (int)func_0202b8a8(card) < level && type == func_0202e8ec(card) && func_ov002_021ca3f0(player, card) != 0 && func_ov002_021b9ba0(own) != 0)
                func_ov002_02253458(other, 14, idx);
            idx++;
            row++;
            own++;
        } while (idx < base->graveCount);
    }
}
