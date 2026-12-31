#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_activation.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_slot_effects.h"
#include "../game/ov002_summon_rules.h"

int Ov002_CanActivateSetTwoCardsDuringEnemyBattle(Ov002Effect *self, Ov002Effect *unused1) {
    if (gOv002_Duel.turnPlayer == self->player) {
        return 0;
    }
    if (gOv002_Duel.phase != 3) {
        return 0;
    }
    if (Ov002_CountFreeMonsterZonesFor(self,self->player) < 2) {
        return 0;
    }
    if (gOv002_Duel.players[self->player & 1].deckCount < 2) {
        return 0;
    }
    if (Ov002_CanSpecialSummon(self->player) == 0) {
        return 0;
    }
    return Ov002_LacksSetBlockingPlayerEffect(self->player) != 0;
}
