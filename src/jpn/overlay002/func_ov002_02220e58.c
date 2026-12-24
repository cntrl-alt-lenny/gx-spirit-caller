#include "../game/ov002_duel.h"

struct Ov002Self { u16 f0; u16 b0 : 1; };

extern int func_ov002_021d5918(struct Ov002Self *, int, int, int, u16, u16);
extern void func_ov002_021d630c(struct Ov002Self *, int, int, int);
extern int func_ov002_021d6718(struct Ov002Self *, int, int, int, int);
extern void func_ov002_021e267c(int side, int, int, int);
int func_ov002_02220e58(struct Ov002Self *self) {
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
                func_ov002_021d6718(self, player, i, row->slots[i].active == 0, 2);
            } else if (row->slots[i].active == 0) {
                func_ov002_021d630c(self, player, i, 2);
            }
            func_ov002_021d5918(self, 1-self->b0, i, self->f0, 3, 500);
        }
    }
    func_ov002_021e267c(1-self->b0, self->f0, 1, 0);
    return 0;
}
