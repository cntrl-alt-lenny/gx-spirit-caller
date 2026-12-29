#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_summon_rules.h"

int Ov002_CanActivateNinjitsuArtOfTransformation(Ov002Effect *self) {
    if (Ov002_CanSpecialSummon(self->player) != 0) {
        return ((int)gOv002_Duel.players[self->player & 1].deckCount
                + Ov002_CountHandExceptSource(self, self->player)) != 0;
    }
    return 0;
}
