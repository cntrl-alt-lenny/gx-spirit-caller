#include "../game/ov002_duel.h"

struct Ov002Self { u16 f0; u16 b0 : 1; };

extern int func_ov002_021d5918(struct Ov002Self *, int, int, u16, u16, u16);
extern void Ov002_FlipCardByEffect(struct Ov002Self *self, int, int, int);
extern int Ov002_TryChangePosition(struct Ov002Self *self, int player, int idx, int, int);
extern void Ov002_AddPlayerEffect(int player, int, int, int);
int Ov002_ResolveAmazonessArchers(struct Ov002Self *self) {
    unsigned int id;
    int i;
    int player;
    Ov002Player *row;
    for (i=0; i<5; i++) {
        player = 1-self->b0;
        row = &data_ov002_022cf08c.players[player&1];
        id = row->slots[i].card.id;
        if (id != 0) {
            if (row->slots[i].value != 0) {
                Ov002_TryChangePosition(self, player, i, row->slots[i].active == 0, 2);
            } else if (row->slots[i].active == 0) {
                Ov002_FlipCardByEffect(self, player, i, 2);
            }
            func_ov002_021d5918(self, 1-self->b0, i, self->f0, 3, 500);
        }
    }
    Ov002_AddPlayerEffect(1-self->b0, self->f0, 1, 0);
    return 0;
}
