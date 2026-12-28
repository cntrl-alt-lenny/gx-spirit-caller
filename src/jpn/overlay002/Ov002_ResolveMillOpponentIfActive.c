#include "../game/ov002_effect.h"
#include "../game/ov002_duel.h"

extern int Ov002_ResolveMillOpponentDeck(Ov002Effect *effect, Ov002Effect *unusedPrevious);
int Ov002_ResolveMillOpponentIfActive(Ov002Effect *self, Ov002Effect *unused) {
    int player=self->player;
    int slot=self->slot;
    Ov002CardWord *key = &gOv002_Duel.players[player&1].slots[slot].card;
    if (self->copy != key->index*2+key->player) return 0;
    if (gOv002_Duel.players[player&1].slots[slot].active==0) return 0;
    return Ov002_ResolveMillOpponentDeck(self, unused);
}
