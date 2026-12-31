#include "game/card_ids.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_summon_rules.h"

int Ov002_CanActivateOjamaTrio(Ov002Effect *self) {
    if (Ov002_CanSpecialSummon(self->player) == 0) {
        return 0;
    }
    if (Ov002_IsSummonTypeAndAttributeAllowed(self->player, OJAMA_TOKEN_1670) == 0) {
        return 0;
    }
    return Ov002_CountFreeMonsterZonesFor(self, 1 - self->player) >= 3;
}
