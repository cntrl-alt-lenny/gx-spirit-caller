#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_activation.h"
#include "../game/ov002_activation_summon.h"

typedef unsigned short u16;
/* Require a nonempty deck and a free-zone summon check before testing the Spell discard. */
int Ov002_CanActivateSummonWithDeckAndSpellCost(Ov002Effect *self, Ov002Effect *arg) {
    int v = (int)gOv002_Duel.players[self->player & 1].deckCount;
    if (v == 0) {
        return 0;
    }
    if (Ov002_CanActivateSpecialSummonWithFreeZone(self, arg) == 0) {
        return 0;
    }
    return Ov002_CanActivateDiscardSpellOnce(self, arg);
}
