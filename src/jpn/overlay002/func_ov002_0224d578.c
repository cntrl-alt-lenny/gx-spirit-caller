#include "../game/ov002_duel.h"

extern int func_0202e1e0(int x);
extern int func_0202b8fc(int unused0);
extern int func_ov002_021b9048(int a, int b);
extern void func_ov002_02253370(int player, int kind, int idx);
void func_ov002_0224d578(int player) {
    int side = player & 1;
    unsigned int idx = 0;
    unsigned int count = data_ov002_022cf08c.players[side].graveCount;
    if (count > idx) {
        int id;
        Ov002CardWord *row = data_ov002_022cf08c.players[side].grave;
        Ov002Player *base = &data_ov002_022cf08c.players[side];
        do {
            id = row->id;
            if (func_0202e1e0(id) != 0 && func_0202b8fc(id) <= 0x5dc && func_ov002_021b9048(id, 3) != 0) {
                func_ov002_02253370(player, 14, idx);
            }
            idx++;
            row++;
        } while (idx < base->graveCount);
    }
}
