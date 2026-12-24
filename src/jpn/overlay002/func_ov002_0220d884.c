#include "../game/ov002_duel.h"

struct Input { unsigned short pad; unsigned short side:1, idx:5, rest:10; };
struct State { int side, idx, pad, value; int rest[10]; };

extern struct State gOv002_BattleSides[];
extern int gOv002_Battle[];

extern int func_ov002_021b3538(int player, int idx);
int func_ov002_0220d884(struct Input *p) {
    int side = data_ov002_022cf08c.turnPlayer;
    struct State *a = &gOv002_BattleSides[side];
    struct State *b = &gOv002_BattleSides[1-side];
    int id = func_ov002_021b3538(p->side, p->idx);
    if (gOv002_Battle[2]) return 0;
    if (id != (unsigned short)((unsigned char)a->side | ((unsigned char)a->idx << 8))) {
        Ov002Slot *s = &data_ov002_022cf08c.players[a->side & 1].slots[a->idx];
        if (a->value == s->card.index * 2 + s->card.player) return 1;
    }
    if (id != (unsigned short)((unsigned char)b->side | ((unsigned char)b->idx << 8))) {
        Ov002Slot *s = &data_ov002_022cf08c.players[b->side & 1].slots[b->idx];
        if (b->value == s->card.index * 2 + s->card.player) return 1;
    }
    return 0;
}
