#include "../game/ov002_duel.h"

extern int Card_GetFlipKind(int id);

struct Arg {
    u16 f0;
    u16 player : 1;
    u16 kind : 5;
    u16 _p2 : 10;
    u16 a : 1;
    u16 b : 1;
    u16 c : 1;
    u16 _p4 : 3;
    u16 key : 9;
    u16 _p5 : 1;
};

int Ov002_ResolveRoyalCommand(struct Arg *p, u16 *q)
{
    int key = p->key;
    Ov002CardWord *row = &data_ov002_022cf08c.players[p->player & 1].slots[p->kind].card;
    if (key != row->index * 2 + row->player) {
        return 0;
    }
    if (q != 0) {
        if (Card_GetFlipKind(*q) == 1) {
            p->b = 1;
            p->c = p->b;
        }
    }
    return 0;
}
