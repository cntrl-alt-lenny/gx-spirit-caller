#include "../game/ov002_effect.h"
#include "../game/ov002_activation.h"
#include "../game/ov002_field_counts.h"

int Ov002_CanActivateDiscardSpellWithFreeZone(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_CountFreeMonsterZones(effect->player) == 0) {
        return 0;
    }
    return Ov002_CanActivateDiscardSpellOnce(effect, previous);
}
