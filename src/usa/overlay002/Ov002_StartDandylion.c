#include "../game/ov002_effect.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_summon_rules.h"

/* Require two free monster zones. Return 1 if the summon is allowed or -1 if blocked. */

int Ov002_StartDandylion(Ov002Effect *self) {
    int key = self->player ^ self->swapPlayer;
    if (Ov002_CountFreeMonsterZonesFor(self, key) < 2) {
        return -1;
    }
    if (Ov002_CanSpecialSummon(key) != 0) {
        return 1;
    }
    return -1;
}
