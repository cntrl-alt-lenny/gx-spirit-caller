#include "../game/ov002_effect.h"
#include "../game/ov002_activation_summon.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_summon_rules.h"

int Ov002_CanActivateSummonFromBothGraves(Ov002Effect *self, Ov002Effect *unused1) {
    int i;
    if (Ov002_CanSpecialSummon(self->player) == 0) {
        return 0;
    }
    for (i = 0; i < 2; i++) {
        if (Ov002_CountFreeMonsterZonesFor(self, i) == 0) {
            return 0;
        }
        if (Ov002_CountListableCards(i, self->id, 0) == 0) {
            return 0;
        }
    }
    return 1;
}
