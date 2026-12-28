#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"

extern void Ov002_DisableSlotCopyAndShowNegation(int player, int area, int copy);
extern void Ov002_FlipCardByEffect(const Ov002Effect *effect, int player, int slot, int checkFlip);

int Ov002_ResolveMalfunction(Ov002Effect *self, Ov002Effect *ent) {
    Ov002Player *s = gOv002_Duel.players;
    Ov002Slot *r;
    ent->activationNegated = 1;
    ent->effectNegated = ent->activationNegated;
    ent->sendToGrave = ent->effectNegated;
    r = &s[ent->player & 1].slots[ent->slot];
    if ((r->card.index * 2 + r->card.player) == ent->copy) {
        Ov002_DisableSlotCopyAndShowNegation(ent->player, ent->slot, ent->copy);
        Ov002_FlipCardByEffect(self, ent->player, ent->slot, 0);    }
    return 0;
}
