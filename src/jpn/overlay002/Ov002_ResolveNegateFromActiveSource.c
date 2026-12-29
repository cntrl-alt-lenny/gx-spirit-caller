#include "../game/ov002_effect.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_resolve.h"

int Ov002_ResolveNegateFromActiveSource(Ov002Effect *self, Ov002Effect *event) {
    int player = self->player;
    int idx = self->slot;
    Ov002CardWord *w = &gOv002_Duel.players[player & 1].slots[idx].card;

    if (self->copy != w->index * 2 + w->player) {
        return 0;
    }
    if (gOv002_Duel.players[player & 1].slots[idx].active == 0) {
        return 0;
    }
    return Ov002_ResolveNegateAndMarkSpellOrTrap(self, event);
}
