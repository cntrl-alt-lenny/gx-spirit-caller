#include "../game/ov002_duel.h"

struct Self { unsigned short f0, f2; unsigned short pad:6; unsigned short tag:9; unsigned short rest:1; };

extern unsigned int func_0202b824(int id);
extern int func_ov002_021c1e10(struct Self *, int, int);
extern int func_ov002_021c1fa4(struct Self *, int, int, int);
int func_ov002_021e8bc4(struct Self *self, int player, int idx) {
    unsigned int id;
    id = data_ov002_022cf08c.players[player & 1].slots[idx].card.id;
    if (id == 0) return 0;
    if (idx < 5 || idx > 10) return 0;
    if (data_ov002_022cf08c.players[player & 1].slots[idx].active != 0) {
        if (((data_ov002_022cf08c.players[player & 1].slots[idx].flags >> 9) & 1) == 0) {
            if (func_0202b824(id) == 0x17) return 0;
        }
    }
    if (data_ov002_022cf08c.players[player & 1].slots[idx].card.index * 2 + data_ov002_022cf08c.players[player & 1].slots[idx].card.player == self->tag) return 0;
    if (func_ov002_021c1e10(self, player, idx) == 0) return 0;
    return func_ov002_021c1fa4(self, player, idx, 1) != 0;
}
