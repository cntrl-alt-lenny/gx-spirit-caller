#include "../game/ov002_effect.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_summon_rules.h"

int Ov002_CanActivateSummonTwoFromList(Ov002Effect *self) {
    if (Ov002_CanSpecialSummon(self->player) == 0) {
        return 0;
    }
    if (Ov002_CountFreeMonsterZones(self->player) < 2) {
        return 0;
    }
    return Ov002_CountListableCards(self->player, self->id, 0) >= 2;
}
