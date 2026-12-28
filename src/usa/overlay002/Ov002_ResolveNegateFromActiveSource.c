#include "../game/ov002_duel.h"

struct Event {
    u16 id;
    u16 player : 1;
    u16 idx : 5;
    u16 rest : 10;
    u16 pad : 6;
    u16 value : 9;
    u16 pad3 : 1;
};

struct Ov002Effect;
extern int Ov002_ResolveNegateAndMarkSpellOrTrap(void *self, struct Event *previous);

int Ov002_ResolveNegateFromActiveSource(struct Event *self, struct Event *event) {
    int player = self->player;
    int idx = self->idx;
    Ov002CardWord *w = &gOv002_Duel.players[player & 1].slots[idx].card;

    if (self->value != w->index * 2 + w->player) {
        return 0;
    }
    if (gOv002_Duel.players[player & 1].slots[idx].active == 0) {
        return 0;
    }
    return Ov002_ResolveNegateAndMarkSpellOrTrap(self, event);
}
