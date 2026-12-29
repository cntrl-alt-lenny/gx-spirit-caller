#include "../game/ov002_effect.h"
#include "../game/ov002_activation_summon.h"
#include "../game/ov002_field_counts.h"

int Ov002_CanActivateMonsterReborn(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_CountActiveCards(0x12FB) > 0) {
        return 0;
    }
    return Ov002_CanActivateSpecialSummonFromList(effect, previous);
}
