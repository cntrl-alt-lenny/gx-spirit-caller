#include "../game/ov002_duel.h"

extern int func_ov002_021b9dec(int a, int b);
extern int func_ov002_021b8fc8(int arg0, int arg1);
extern int func_ov002_021ba024(int a, int b, int c);
extern int func_0202e2a4(int unused0);
struct Self { unsigned short f0; unsigned short side:1; };
int func_ov002_021f0388(struct Self *self, int player, int idx) {

    int id = data_ov002_022cf08c.players[player & 1].slots[idx].card.id;
    int value = func_ov002_021b9dec(player, idx);
    int i;
    int count;
    if (id == 0) return 0;
    if (player != self->side) return 0;
    if (idx >= 5) return 0;
    if (data_ov002_022cf08c.players[player & 1].slots[idx].active == 0) return 0;
    if (func_ov002_021b8fc8(player, idx) == 0) return 0;
    if (func_0202e2a4(id) != 0) return 0;
    count = 0;
    for (i = 0; i <= 4; i++) {
        if (data_ov002_022cf08c.players[player & 1].slots[i].active != 0) {
            if (func_ov002_021ba024(player, i, value) != 0) count++;
        }
    }
    return count == 3;
}
