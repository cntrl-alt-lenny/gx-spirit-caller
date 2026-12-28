#include "../game/ov002_duel.h"

typedef struct {
    u16 pad0;
    u16 a : 1;
    u16 b : 5;
    u16 rest1 : 10;
    u16 pad2 : 6;
    u16 c : 9;
    u16 rest2 : 1;
} Arg;

int Ov002_StartRequireSameFaceUpCard(Arg *p)
{
    int a = p->a & 1;
    int b = p->b;
    Ov002CardWord *w = &gOv002_Duel.players[a].slots[b].card;

    if (p->c != w->index * 2 + w->player) {
        return -1;
    }
    if (gOv002_Duel.players[a].slots[b].active != 0) {
        return 1;
    }
    return -1;
}
