#include "game/ov002_effect_cards.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_card_search.h"

int Ov002_CanActivateJudgmentOfPharaoh(Ov002Effect *self) {
    if (Ov002_CountInGraveByExactId(self->player, YU_JO_FRIENDSHIP) != 0) {
        return 1;
    }
    return Ov002_CountInGraveByExactId(self->player, UNITY) != 0;
}
