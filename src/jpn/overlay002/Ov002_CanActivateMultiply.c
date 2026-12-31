#include "game/card_ids.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_summon_rules.h"

int Ov002_CanActivateMultiply(Ov002Effect *self) {
    if (Ov002_CanSpecialSummon(self->player) == 0) {
        return 0;
    }
    return Ov002_IsSummonTypeAndAttributeAllowed(self->player, KURIBOH_TOKEN) != 0;
}
